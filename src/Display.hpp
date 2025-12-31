/*
 * Li - Enhanced Directory Listing Tool
 * Display Engine - Rendering Logic
 * 
 * Copyright (c) 2025 Lotus-OS Core
 * Licensed under MIT License
 */

#ifndef DISPLAY_HPP
#define DISPLAY_HPP

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <algorithm>
#include <cmath>
#include <fstream>

#include "Args.hpp"
#include "FileSystem.hpp"
#include "Theme.hpp"
#include "Utils.hpp"
#include "Git.hpp"

class Display {
private:
    const Args& args_;
    static int terminal_width_;
    
public:
    Display(const Args& args, int width) : args_(args) {
        terminal_width_ = width > 0 ? width : Utils::get_terminal_width();
    }
    
    static void set_terminal_width(int width) {
        terminal_width_ = width > 0 ? width : Utils::get_terminal_width();
    }
    
    // Grid view (default ls behavior)
    void render_grid(const std::vector<FileInfo>& files) {
        if (files.empty()) return;
        
        std::vector<std::string> names;
        names.reserve(files.size());
        
        for (const auto& file : files) {
            names.push_back(format_name(file));
        }
        
        // Calculate column widths
        std::vector<size_t> col_widths;
        calculate_column_widths(names, col_widths);
        
        // Print in columns
        size_t cols = col_widths.size();
        size_t rows = (names.size() + cols - 1) / cols;
        
        for (size_t row = 0; row < rows; ++row) {
            for (size_t col = 0; col < cols; ++col) {
                size_t idx = row + col * rows;
                if (idx < names.size()) {
                    std::cout << std::left << std::setw(col_widths[col]) << names[idx];
                }
            }
            std::cout << "\n";
        }
    }
    
    // Long format listing
    void render_long(const std::vector<FileInfo>& files, const GitStatus& git) {
        if (files.empty()) return;
        
        // Print git branch if available
        if (git.is_repo && !git.branch.empty()) {
            std::cout << Colors::YELLOW << "On branch " << git.branch << Colors::RESET << "\n\n";
        }
        
        // Calculate column widths
        size_t inode_width = 0;
        size_t size_width = 0;
        size_t name_width = 0;
        
        for (const auto& file : files) {
            if (args_.show_inode) {
                inode_width = std::max(inode_width, std::to_string(file.inode).length());
            }
            size_width = std::max(size_width, format_size(file.size).length());
            name_width = std::max(name_width, format_name(file).length());
        }
        
        // Print each file
        for (size_t i = 0; i < files.size(); ++i) {
            const auto& file = files[i];
            
            // Permissions
            std::cout << get_permission_string(file.permissions, file.is_directory,
                                               file.is_symlink, file.is_socket,
                                               file.is_pipe, file.is_char_device,
                                               file.is_block_device);
            
            // Hard links
            std::cout << " " << std::right << std::setw(2) << file.hardlinks;
            
            // Owner
            if (!args_.omit_owner) {
                std::cout << " " << std::left << std::setw(8) << Utils::get_username(file.owner);
            }
            
            // Group
            if (!args_.omit_group) {
                std::cout << " " << std::left << std::setw(8) << Utils::get_groupname(file.group);
            }
            
            // Size
            if (file.is_directory) {
                std::cout << " " << std::right << std::setw(size_width + 3) << "-";
            } else {
                std::cout << " " << std::right << std::setw(size_width) << format_size(file.size);
            }
            
            // Time
            std::cout << " " << format_time(file.mod_time);
            
            // Name with color/icon
            std::cout << " " << format_file_name(file);
            
            // Symlink target
            if (file.is_symlink) {
                std::cout << " -> " << Colors::CYAN << file.symlink_target << Colors::RESET;
            }
            
            std::cout << "\n";
        }
    }
    
    // Zebra striped listing
    void render_zebra(const std::vector<FileInfo>& files, const GitStatus& git) {
        if (files.empty()) return;
        
        for (size_t i = 0; i < files.size(); ++i) {
            const auto& file = files[i];
            
            // Zebra background
            std::string zebra_bg = g_theme.get_zebra_color(i);
            std::cout << zebra_bg;
            
            // Permissions
            std::cout << " " << get_permission_string(file.permissions, file.is_directory,
                                                       file.is_symlink, file.is_socket,
                                                       file.is_pipe, file.is_char_device,
                                                       file.is_block_device);
            
            // Size
            std::cout << " " << std::right << std::setw(8) << format_size(file.size);
            
            // Time
            std::cout << " " << format_time(file.mod_time);
            
            // Name with color/icon
            std::cout << " " << format_file_name(file);
            
            std::cout << Colors::RESET << "\n";
        }
    }
    
    // Table format
    void render_table(const std::vector<FileInfo>& files, const GitStatus& git) {
        if (files.empty()) return;
        
        // Calculate column widths
        size_t name_width = 0;
        size_t size_width = 0;
        
        for (const auto& file : files) {
            name_width = std::max(name_width, format_name(file).length());
            size_width = std::max(size_width, format_size(file.size).length());
        }
        
        // Print header if needed
        // Print each file
        for (const auto& file : files) {
            std::cout << std::left << std::setw(name_width) << format_file_name(file);
            std::cout << "  ";
            std::cout << std::right << std::setw(size_width) << format_size(file.size);
            std::cout << "\n";
        }
    }
    
    // Two column format
    void render_two_column(const std::vector<FileInfo>& files) {
        if (files.empty()) return;
        
        // Calculate max name length
        size_t max_len = 0;
        for (const auto& file : files) {
            max_len = std::max(max_len, format_name(file).length());
        }
        
        // Add padding
        max_len += 2;
        
        // Calculate columns
        size_t cols = std::max(1, terminal_width_ / static_cast<int>(max_len));
        size_t rows = (files.size() + cols - 1) / cols;
        
        for (size_t row = 0; row < rows; ++row) {
            for (size_t col = 0; col < cols; ++col) {
                size_t idx = row + col * rows;
                if (idx < files.size()) {
                    std::cout << std::left << std::setw(max_len) << format_file_name(files[idx]);
                }
            }
            std::cout << "\n";
        }
    }
    
    // Tree view
    void render_tree(const std::vector<FileInfo>& files, const std::filesystem::path& base_path, 
                     const GitStatus& git) {
        if (files.empty()) return;
        
        // Print git branch if available
        if (git.is_repo && !git.branch.empty()) {
            std::cout << Colors::YELLOW << "On branch " << git.branch << Colors::RESET << "\n";
        }
        
        // Render tree recursively
        render_tree_recursive(files, base_path, "", true);
    }
    
    void render_stats(const std::vector<FileInfo>& files) {
        uintmax_t total_size = 0;
        size_t dir_count = 0;
        size_t file_count = 0;
        size_t hidden_count = 0;
        
        for (const auto& file : files) {
            total_size += file.size;
            if (file.is_directory) dir_count++;
            else file_count++;
            if (file.is_hidden) hidden_count++;
        }
        
        std::cout << "\n";
        std::cout << "Total: " << files.size() << " items";
        if (args_.human_readable) {
            std::cout << " (" << format_size(total_size) << ")";
        }
        std::cout << "\n";
        std::cout << "  Directories: " << dir_count << "\n";
        std::cout << "  Files: " << file_count << "\n";
        std::cout << "  Hidden: " << hidden_count << "\n";
    }
    
private:
    void calculate_column_widths(const std::vector<std::string>& names, 
                                  std::vector<size_t>& widths) {
        if (names.empty()) return;
        
        size_t max_width = terminal_width_ - 1;
        size_t num_cols = std::min(names.size(), static_cast<size_t>(terminal_width_ / 4));
        if (num_cols == 0) num_cols = 1;
        
        // Binary search for optimal column count
        size_t best_cols = 1;
        size_t best_waste = max_width;
        
        for (size_t cols = 1; cols <= names.size(); ++cols) {
            size_t col_width = 0;
            for (size_t i = 0; i < names.size(); ++i) {
                if (i % cols == 0) {
                    col_width = std::max(col_width, names[i].length());
                }
            }
            
            size_t total_width = cols * (col_width + 2) - 2;
            if (total_width <= max_width) {
                size_t waste = max_width - total_width;
                if (waste < best_waste) {
                    best_waste = waste;
                    best_cols = cols;
                }
            }
        }
        
        widths.resize(best_cols);
        for (size_t i = 0; i < best_cols; ++i) {
            widths[i] = 0;
            for (size_t j = i; j < names.size(); j += best_cols) {
                widths[i] = std::max(widths[i], names[j].length());
            }
        }
    }
    
    std::string format_name(const FileInfo& file) {
        std::string name = file.name;
        
        // Add classify character
        if (args_.classify) {
            name += g_theme.get_classify_char(file.is_directory, file.is_symlink,
                                               file.is_executable, file.is_socket,
                                               file.is_pipe);
        }
        
        return name;
    }
    
    std::string format_file_name(const FileInfo& file) {
        std::string name = format_name(file);
        
        // Get color
        std::string color = g_theme.get_color(file.extension, file.is_directory,
                                               file.is_symlink, file.is_executable,
                                               file.is_hidden, file.is_socket,
                                               file.is_pipe, !file.symlink_valid);
        
        // Get icon
        std::string icon = g_theme.get_icon(file.extension, file.is_directory,
                                             file.is_symlink, file.is_executable,
                                             file.is_socket, file.is_pipe);
        
        // Format with color and icon
        std::string result;
        if (!icon.empty()) {
            result = color + icon + " " + name + Colors::RESET;
        } else {
            result = color + name + Colors::RESET;
        }
        
        return result;
    }
    
    std::string format_size(uintmax_t size) const {
        if (!args_.human_readable) {
            return std::to_string(size);
        }
        
        static const char* units[] = {"B", "K", "M", "G", "T", "P"};
        double value = static_cast<double>(size);
        int unit = 0;
        
        if (args_.si_units) {
            while (value >= 1000.0 && unit < 5) {
                value /= 1000.0;
                unit++;
            }
        } else {
            while (value >= 1024.0 && unit < 5) {
                value /= 1024.0;
                unit++;
            }
        }
        
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << value << units[unit];
        return oss.str();
    }
    
    std::string format_time(const std::filesystem::file_time_type& ftime) const {
        auto time = std::chrono::file_clock::to_sys(ftime);
        auto now = std::chrono::system_clock::now();
        auto duration = now - time;
        auto days = std::chrono::duration_cast<std::chrono::days>(duration);
        
        std::ostringstream oss;
        
        switch (args_.time_style) {
            case Args::TimeStyle::FULL_ISO: {
                auto time_t = std::chrono::system_clock::to_time_t(time);
                oss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S %z");
                break;
            }
            case Args::TimeStyle::LONG_ISO: {
                auto time_t = std::chrono::system_clock::to_time_t(time);
                oss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M");
                break;
            }
            case Args::TimeStyle::ISO: {
                auto time_t = std::chrono::system_clock::to_time_t(time);
                oss << std::put_time(std::localtime(&time_t), "%m-%d %H:%M");
                break;
            }
            case Args::TimeStyle::RELATIVE: {
                if (days.count() > 365) {
                    auto time_t = std::chrono::system_clock::to_time_t(time);
                    oss << std::put_time(std::localtime(&time_t), "%Y-%m-%d");
                } else if (days.count() > 0) {
                    oss << days.count() << " days ago";
                } else {
                    auto hours = std::chrono::duration_cast<std::chrono::hours>(duration).count();
                    if (hours > 0) {
                        oss << hours << " hours ago";
                    } else {
                        auto minutes = std::chrono::duration_cast<std::chrono::minutes>(duration).count();
                        if (minutes > 0) {
                            oss << minutes << " minutes ago";
                        } else {
                            oss << "just now";
                        }
                    }
                }
                break;
            }
        }
        
        return oss.str();
    }
    
    std::string get_permission_string(std::filesystem::perms perms, bool is_dir, bool is_symlink,
                                       bool is_socket, bool is_pipe, bool is_char,
                                       bool is_block) {
        std::string result;
        
        // File type
        if (is_dir) result += "d";
        else if (is_symlink) result += "l";
        else if (is_socket) result += "s";
        else if (is_pipe) result += "p";
        else if (is_char) result += "c";
        else if (is_block) result += "b";
        else result += "-";
        
        // Owner permissions
        result += (perms & std::filesystem::perms::owner_read) != std::filesystem::perms::none ? "r" : "-";
        result += (perms & std::filesystem::perms::owner_write) != std::filesystem::perms::none ? "w" : "-";
        if ((perms & std::filesystem::perms::owner_exec) != std::filesystem::perms::none) {
            result += (perms & std::filesystem::perms::set_uid) != std::filesystem::perms::none ? "s" : "x";
        } else {
            result += (perms & std::filesystem::perms::set_uid) != std::filesystem::perms::none ? "S" : "-";
        }
        
        // Group permissions
        result += (perms & std::filesystem::perms::group_read) != std::filesystem::perms::none ? "r" : "-";
        result += (perms & std::filesystem::perms::group_write) != std::filesystem::perms::none ? "w" : "-";
        if ((perms & std::filesystem::perms::group_exec) != std::filesystem::perms::none) {
            result += (perms & std::filesystem::perms::set_gid) != std::filesystem::perms::none ? "s" : "x";
        } else {
            result += (perms & std::filesystem::perms::set_gid) != std::filesystem::perms::none ? "S" : "-";
        }
        
        // Other permissions
        result += (perms & std::filesystem::perms::others_read) != std::filesystem::perms::none ? "r" : "-";
        result += (perms & std::filesystem::perms::others_write) != std::filesystem::perms::none ? "w" : "-";
        if ((perms & std::filesystem::perms::others_exec) != std::filesystem::perms::none) {
            result += (perms & std::filesystem::perms::sticky_bit) != std::filesystem::perms::none ? "t" : "x";
        } else {
            result += (perms & std::filesystem::perms::sticky_bit) != std::filesystem::perms::none ? "T" : "-";
        }
        
        return result;
    }
    
    void render_tree_recursive(const std::vector<FileInfo>& files,
                               const std::filesystem::path& base_path,
                               const std::string& prefix,
                               bool is_last) {
        // Print the item at this level
        std::cout << prefix;
        std::cout << (is_last ? "└── " : "├── ");
        
        if (files.empty()) {
            std::cout << format_file_name(files[0]) << "\n";
            return;
        }
        
        std::cout << format_file_name(files[0]) << "\n";
        
        if (files[0].is_directory) {
            // Get subdirectory contents
            std::vector<FileInfo> subfiles;
            try {
                for (const auto& entry : std::filesystem::directory_iterator(files[0].path)) {
                    FileInfo info;
                    if (get_file_info(entry.path(), info)) {
                        subfiles.push_back(info);
                    }
                }
            } catch (...) {
                // Skip inaccessible directories
            }
            
            if (!subfiles.empty()) {
                std::string new_prefix = prefix + (is_last ? "    " : "│   ");
                render_tree_recursive(subfiles, files[0].path, new_prefix, true);
            }
        }
    }
    
    bool get_file_info(const std::filesystem::path& path, FileInfo& info) {
        try {
            info.path = path;
            info.name = path.filename().string();
            return true;
        } catch (...) {
            return false;
        }
    }
};

int Display::terminal_width_ = 80;

#endif // DISPLAY_HPP
