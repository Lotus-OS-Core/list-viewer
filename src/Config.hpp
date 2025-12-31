/*
 * Li - Enhanced Directory Listing Tool
 * Configuration File Parser
 * 
 * Copyright (c) 2025 Lotus-OS Core
 * Licensed under MIT License
 */

#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <string>
#include <map>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>

namespace fs = std::filesystem;

struct Config {
    // Theme settings
    std::string theme;
    
    // Display defaults
    bool show_hidden;
    bool show_inode;
    bool long_format;
    bool recursive;
    bool human_readable;
    bool dirs_first;
    bool show_icons;
    bool show_colors;
    
    // Sorting defaults
    std::string sort_by;
    bool reverse_sort;
    
    // Time settings
    std::string time_style;
    
    // Git settings
    bool enable_git;
    
    // Colors
    std::string dir_color;
    std::string file_color;
    std::string exec_color;
    std::string link_color;
    std::string special_color;
    
    // Custom sections storage
    std::map<std::string, std::map<std::string, std::string>> sections;
    
    Config() {
        // Set defaults
        theme = "auto";
        show_hidden = false;
        show_inode = false;
        long_format = false;
        recursive = false;
        human_readable = false;
        dirs_first = true;
        show_icons = true;
        show_colors = true;
        sort_by = "name";
        reverse_sort = false;
        time_style = "long-iso";
        enable_git = true;
        
        // Default colors
        dir_color = "blue";
        file_color = "white";
        exec_color = "green";
        link_color = "cyan";
        special_color = "yellow";
    }
    
    // Load configuration from file
    bool load(const std::string& filepath) {
        fs::path path(filepath);
        
        if (!fs::exists(path)) {
            return false;
        }
        
        std::ifstream file(path);
        if (!file.is_open()) {
            return false;
        }
        
        std::string line;
        std::string current_section;
        
        while (std::getline(file, line)) {
            // Skip empty lines and comments
            line = trim(line);
            if (line.empty() || line[0] == '#' || line[0] == ';') {
                continue;
            }
            
            // Handle section headers
            if (line[0] == '[') {
                size_t end = line.find(']');
                if (end != std::string::npos) {
                    current_section = line.substr(1, end - 1);
                    trim(current_section);
                }
                continue;
            }
            
            // Handle key-value pairs
            size_t pos = line.find('=');
            if (pos == std::string::npos) {
                continue;
            }
            
            std::string key = trim(line.substr(0, pos));
            std::string value = trim(line.substr(pos + 1));
            
            // Remove quotes from value
            if ((value.front() == '"' && value.back() == '"') ||
                (value.front() == '\'' && value.back() == '\'')) {
                value = value.substr(1, value.length() - 2);
            }
            
            // Store in section
            sections[current_section][key] = value;
            
            // Apply to config
            apply_setting(current_section, key, value);
        }
        
        return true;
    }
    
    // Load default configuration
    bool load_default() {
        // Try user config
        fs::path user_config = get_user_config_path();
        if (fs::exists(user_config)) {
            return load(user_config.string());
        }
        
        // Try system config
        fs::path system_config = get_system_config_path();
        if (fs::exists(system_config)) {
            return load(system_config.string());
        }
        
        return false;
    }
    
    // Get user config path
    static fs::path get_user_config_path() {
        const char* home = std::getenv("HOME");
        if (home) {
            fs::path config_dir = fs::path(home) / ".config" / "li" / "config.ini";
            return config_dir;
        }
        return fs::path();
    }
    
    // Get system config path
    static fs::path get_system_config_path() {
        return fs::path("/etc/li.conf");
    }
    
    // Save configuration
    bool save(const std::string& filepath) {
        std::ofstream file(filepath);
        if (!file.is_open()) {
            return false;
        }
        
        file << "# Li Configuration File\n";
        file << "# Generated automatically\n\n";
        
        file << "[general]\n";
        file << "theme=" << theme << "\n";
        file << "show_hidden=" << bool_to_string(show_hidden) << "\n";
        file << "show_inode=" << bool_to_string(show_inode) << "\n";
        file << "long_format=" << bool_to_string(long_format) << "\n";
        file << "recursive=" << bool_to_string(recursive) << "\n";
        file << "human_readable=" << bool_to_string(human_readable) << "\n";
        file << "dirs_first=" << bool_to_string(dirs_first) << "\n";
        file << "show_icons=" << bool_to_string(show_icons) << "\n";
        file << "show_colors=" << bool_to_string(show_colors) << "\n";
        file << "sort_by=" << sort_by << "\n";
        file << "reverse_sort=" << bool_to_string(reverse_sort) << "\n";
        file << "time_style=" << time_style << "\n";
        file << "enable_git=" << bool_to_string(enable_git) << "\n";
        file << "\n";
        
        file << "[colors]\n";
        file << "dir_color=" << dir_color << "\n";
        file << "file_color=" << file_color << "\n";
        file << "exec_color=" << exec_color << "\n";
        file << "link_color=" << link_color << "\n";
        file << "special_color=" << special_color << "\n";
        
        file.close();
        return true;
    }
    
    // Get a setting value
    std::string get(const std::string& section, const std::string& key, 
                    const std::string& default_value = "") const {
        auto section_it = sections.find(section);
        if (section_it == sections.end()) {
            return default_value;
        }
        
        auto key_it = section_it->second.find(key);
        if (key_it == section_it->second.end()) {
            return default_value;
        }
        
        return key_it->second;
    }
    
    // Set a setting value
    void set(const std::string& section, const std::string& key, 
             const std::string& value) {
        sections[section][key] = value;
    }
    
private:
    void apply_setting(const std::string& section, const std::string& key,
                       const std::string& value) {
        // General settings
        if (section == "general" || section.empty()) {
            if (key == "theme") theme = value;
            else if (key == "show_hidden") show_hidden = string_to_bool(value);
            else if (key == "show_inode") show_inode = string_to_bool(value);
            else if (key == "long_format") long_format = string_to_bool(value);
            else if (key == "recursive") recursive = string_to_bool(value);
            else if (key == "human_readable") human_readable = string_to_bool(value);
            else if (key == "dirs_first") dirs_first = string_to_bool(value);
            else if (key == "show_icons") show_icons = string_to_bool(value);
            else if (key == "show_colors") show_colors = string_to_bool(value);
            else if (key == "sort_by") sort_by = value;
            else if (key == "reverse_sort") reverse_sort = string_to_bool(value);
            else if (key == "time_style") time_style = value;
            else if (key == "enable_git") enable_git = string_to_bool(value);
        }
        
        // Color settings
        if (section == "colors" || section == "color") {
            if (key == "dir_color") dir_color = value;
            else if (key == "file_color") file_color = value;
            else if (key == "exec_color") exec_color = value;
            else if (key == "link_color") link_color = value;
            else if (key == "special_color") special_color = value;
        }
    }
    
    static std::string trim(const std::string& str) {
        size_t start = str.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        
        size_t end = str.find_last_not_of(" \t\r\n");
        return str.substr(start, end - start + 1);
    }
    
    static bool string_to_bool(const std::string& str) {
        std::string lower = str;
        std::transform(lower.begin(), lower.end(), lower.begin(),
            [](unsigned char c) { return std::tolower(c); });
        
        return lower == "true" || lower == "yes" || lower == "1" || lower == "on";
    }
    
    static std::string bool_to_string(bool value) {
        return value ? "true" : "false";
    }
};

#endif // CONFIG_HPP
