/*
 * Li - Enhanced Directory Listing Tool
 * Filesystem Operations
 * 
 * Copyright (c) 2025 Lotus-OS Core
 * Licensed under MIT License
 */

#ifndef FILESYSTEM_HPP
#define FILESYSTEM_HPP

#include <string>
#include <vector>
#include <filesystem>
#include <sys/stat.h>
#include <ctime>
#include <iostream>
#include <pwd.h>
#include <grp.h>
#include <unistd.h>
#include <limits>

namespace fs = std::filesystem;

struct FileInfo {
    fs::path path;
    std::string name;
    std::string extension;
    std::string absolute_path;
    uintmax_t size;
    uintmax_t block_size;
    fs::file_time_type mod_time;
    fs::perms permissions;
    bool is_directory;
    bool is_file;
    bool is_symlink;
    bool is_executable;
    bool is_hidden;
    bool is_pipe;
    bool is_socket;
    bool is_block_device;
    bool is_char_device;
    
    // Additional metadata
    ino_t inode;
    uid_t owner;
    gid_t group;
    nlink_t hardlinks;
    
    // For symlinks
    std::string symlink_target;
    bool symlink_valid;
    
    // Git status (if applicable)
    std::string git_branch;
    bool git_modified;
    bool git_staged;
    bool git_untracked;
    
    FileInfo() : 
        size(0),
        block_size(0),
        is_directory(false),
        is_file(false),
        is_symlink(false),
        is_executable(false),
        is_hidden(false),
        is_pipe(false),
        is_socket(false),
        is_block_device(false),
        is_char_device(false),
        inode(0),
        owner(0),
        group(0),
        hardlinks(1),
        symlink_valid(true),
        git_modified(false),
        git_staged(false),
        git_untracked(false) {}
};

// Filesystem scanner class
class FileSystemScanner {
private:
    struct Args& args_;
    std::string last_error_;
    int max_depth_;
    
public:
    FileSystemScanner(struct Args& args) : args_(args), max_depth_(0) {
        if (args_.recursive) {
            max_depth_ = std::numeric_limits<int>::max();
        }
    }
    
    bool scan(const fs::path& path, std::vector<FileInfo>& files) {
        files.clear();
        last_error_.clear();
        
        try {
            if (!fs::exists(path)) {
                last_error_ = "No such file or directory";
                return false;
            }
            
            if (fs::is_directory(path)) {
                if (args_.recursive) {
                    scan_recursive(path, files, 0);
                } else {
                    scan_directory(path, files);
                }
            } else {
                // Single file
                FileInfo info;
                if (get_file_info(path, info)) {
                    files.push_back(info);
                }
            }
            
            return true;
        } catch (const fs::filesystem_error& e) {
            last_error_ = e.what();
            return false;
        }
    }
    
    const std::string& get_last_error() const {
        return last_error_;
    }
    
    void sort_files(std::vector<FileInfo>& files) {
        if (args_.sort_by == Args::SortBy::NONE) {
            return;  // Don't sort if disabled
        }
        
        std::stable_sort(files.begin(), files.end(), 
            [this](const FileInfo& a, const FileInfo& b) {
                bool a_dir = a.is_directory;
                bool b_dir = b.is_directory;
                
                // Directories first if enabled
                if (args_.group_dirs_first && a_dir != b_dir) {
                    return a_dir;
                }
                
                // Apply sorting
                switch (args_.sort_by) {
                    case Args::SortBy::SIZE:
                        if (a.size != b.size) {
                            return args_.reverse ? a.size > b.size : a.size < b.size;
                        }
                        break;
                        
                    case Args::SortBy::TIME:
                        if (a.mod_time != b.mod_time) {
                            return args_.reverse ? a.mod_time > b.mod_time : a.mod_time < b.mod_time;
                        }
                        break;
                        
                    case Args::SortBy::EXTENSION:
                        if (a.extension != b.extension) {
                            return args_.reverse ? a.extension > b.extension : a.extension < b.extension;
                        }
                        break;
                        
                    case Args::SortBy::TYPE:
                        if (a.is_directory != b.is_directory) {
                            return args_.reverse ? !a.is_directory : a.is_directory;
                        }
                        if (a.is_symlink != b.is_symlink) {
                            return args_.reverse ? !a.is_symlink : a.is_symlink;
                        }
                        break;
                        
                    case Args::SortBy::NAME:
                    default:
                        // Case-insensitive comparison
                        break;
                }
                
                // Default: name comparison
                std::string a_name_lower = to_lower(a.name);
                std::string b_name_lower = to_lower(b.name);
                
                if (a_name_lower != b_name_lower) {
                    return args_.reverse ? a_name_lower > b_name_lower : a_name_lower < b_name_lower;
                }
                
                // If names are equal, use full path
                return args_.reverse ? a.path.string() > b.path.string() : a.path.string() < b.path.string();
            });
    }
    
private:
    void scan_directory(const fs::path& path, std::vector<FileInfo>& files) {
        try {
            for (const auto& entry : fs::directory_iterator(path, 
                fs::directory_options::skip_permission_denied)) {
                
                FileInfo info;
                if (get_file_info(entry.path(), info)) {
                    // Apply hidden file filter
                    if (info.is_hidden && !args_.show_hidden && !args_.show_almost_all) {
                        continue;
                    }
                    // Apply almost-all filter (. and ..)
                    if (args_.show_almost_all && (info.name == "." || info.name == "..")) {
                        continue;
                    }
                    files.push_back(info);
                }
            }
        } catch (const fs::filesystem_error& e) {
            last_error_ = e.what();
        }
    }
    
    void scan_recursive(const fs::path& path, std::vector<FileInfo>& files, int depth) {
        if (depth > max_depth_) return;
        
        try {
            // Add directory entry first
            FileInfo dir_info;
            if (get_file_info(path, dir_info)) {
                if (!args_.show_hidden && !args_.show_almost_all) {
                    if (!dir_info.is_hidden) {
                        files.push_back(dir_info);
                    }
                } else {
                    files.push_back(dir_info);
                }
            }
            
            // Recursively scan contents
            std::vector<fs::directory_entry> entries;
            for (const auto& entry : fs::directory_iterator(path,
                fs::directory_options::skip_permission_denied)) {
                entries.push_back(entry);
            }
            
            for (const auto& entry : entries) {
                FileInfo info;
                if (get_file_info(entry.path(), info)) {
                    // Apply hidden file filter
                    if (info.is_hidden && !args_.show_hidden && !args_.show_almost_all) {
                        continue;
                    }
                    // Apply almost-all filter (. and ..)
                    if (args_.show_almost_all && (info.name == "." || info.name == "..")) {
                        continue;
                    }
                    
                    files.push_back(info);
                    
                    // Recurse into subdirectories
                    if (info.is_directory && !info.is_symlink) {
                        scan_recursive(entry.path(), files, depth + 1);
                    } else if (info.is_symlink && args_.recursive) {
                        // Optionally follow symlinks
                        // scan_recursive(entry.path(), files, depth + 1);
                    }
                }
            }
        } catch (const fs::filesystem_error& e) {
            // Skip permission denied errors
        }
    }
    
    bool get_file_info(const fs::path& path, FileInfo& info) {
        try {
            info.path = path;
            info.name = path.filename().string();
            info.absolute_path = fs::absolute(path).string();
            
            // Get extension
            if (path.has_extension()) {
                info.extension = path.extension().string();
                // Convert to lowercase for consistent matching
                std::transform(info.extension.begin(), info.extension.end(),
                    info.extension.begin(), ::tolower);
            } else {
                info.extension = "";
            }
            
            // Determine if hidden
            info.is_hidden = (!info.name.empty() && info.name[0] == '.');
            
            // Get file status
            fs::file_status status = fs::status(path);
            fs::file_status symlink_status = fs::symlink_status(path);
            
            info.is_directory = fs::is_directory(status);
            info.is_file = fs::is_regular_file(status);
            info.is_symlink = fs::is_symlink(symlink_status);
            info.is_pipe = false;  // Will be set correctly from stat_buf below
            
            // Get more detailed file type info using stat
            struct stat stat_buf;
            if (lstat(path.c_str(), &stat_buf) == 0) {
                info.size = stat_buf.st_size;
                info.block_size = stat_buf.st_blksize;
                info.inode = stat_buf.st_ino;
                info.owner = stat_buf.st_uid;
                info.group = stat_buf.st_gid;
                info.hardlinks = stat_buf.st_nlink;
                
                // File type detection
                info.is_socket = S_ISSOCK(stat_buf.st_mode);
                info.is_pipe = S_ISFIFO(stat_buf.st_mode);
                info.is_block_device = S_ISBLK(stat_buf.st_mode);
                info.is_char_device = S_ISCHR(stat_buf.st_mode);
                
                // Executable check
                info.is_executable = (stat_buf.st_mode & (S_IXUSR | S_IXGRP | S_IXOTH)) != 0;
                info.is_file = S_ISREG(stat_buf.st_mode);
            }
            
            // Get permissions
            info.permissions = status.permissions();
            
            // Get modification time
            info.mod_time = fs::last_write_time(path);
            
            // Get symlink target if applicable
            if (info.is_symlink) {
                auto target = fs::read_symlink(path);
                info.symlink_target = target.string();
                // Check if symlink target exists
                info.symlink_valid = fs::exists(target);
            }
            
            return true;
            
        } catch (const fs::filesystem_error& e) {
            // Skip files we can't access
            return false;
        }
    }
    
    std::string to_lower(const std::string& str) {
        std::string result = str;
        std::transform(result.begin(), result.end(), result.begin(),
            [](unsigned char c) { return std::tolower(c); });
        return result;
    }
};

#endif // FILESYSTEM_HPP
