/*
 * Li - Enhanced Directory Listing Tool
 * Theme Engine - Colors and Icons
 * 
 * Copyright (c) 2025 Lotus-OS Core
 * Licensed under MIT License
 */

#ifndef THEME_HPP
#define THEME_HPP

#include <string>
#include <map>
#include <iostream>
#include <cstdlib>
#include <filesystem>

// ANSI Color Codes
struct Colors {
    // Basic colors
    static const std::string RESET;
    static const std::string BLACK;
    static const std::string RED;
    static const std::string GREEN;
    static const std::string YELLOW;
    static const std::string BLUE;
    static const std::string MAGENTA;
    static const std::string CYAN;
    static const std::string WHITE;
    static const std::string BRIGHT_BLACK;
    static const std::string BRIGHT_RED;
    static const std::string BRIGHT_GREEN;
    static const std::string BRIGHT_YELLOW;
    static const std::string BRIGHT_BLUE;
    static const std::string BRIGHT_MAGENTA;
    static const std::string BRIGHT_CYAN;
    static const std::string BRIGHT_WHITE;
    static const std::string ORANGE;
    static const std::string BRIGHT_ORANGE;
    
    // Bold colors
    static const std::string BOLD_BLACK;
    static const std::string BOLD_RED;
    static const std::string BOLD_GREEN;
    static const std::string BOLD_YELLOW;
    static const std::string BOLD_BLUE;
    static const std::string BOLD_MAGENTA;
    static const std::string BOLD_CYAN;
    static const std::string BOLD_WHITE;
    
    // Background colors
    static const std::string BG_BLACK;
    static const std::string BG_RED;
    static const std::string BG_GREEN;
    static const std::string BG_YELLOW;
    static const std::string BG_BLUE;
    static const std::string BG_MAGENTA;
    static const std::string BG_CYAN;
    static const std::string BG_WHITE;
    
    // 256 color codes for zebra striping
    static const std::string ZEBRA_EVEN;
    static const std::string ZEBRA_ODD;
};

// Initialize static members
const std::string Colors::RESET = "\033[0m";
const std::string Colors::BLACK = "\033[30m";
const std::string Colors::RED = "\033[31m";
const std::string Colors::GREEN = "\033[32m";
const std::string Colors::YELLOW = "\033[33m";
const std::string Colors::BLUE = "\033[34m";
const std::string Colors::MAGENTA = "\033[35m";
const std::string Colors::CYAN = "\033[36m";
const std::string Colors::WHITE = "\033[37m";
const std::string Colors::BRIGHT_BLACK = "\033[90m";
const std::string Colors::BRIGHT_RED = "\033[91m";
const std::string Colors::BRIGHT_GREEN = "\033[92m";
const std::string Colors::BRIGHT_YELLOW = "\033[93m";
const std::string Colors::BRIGHT_BLUE = "\033[94m";
const std::string Colors::BRIGHT_MAGENTA = "\033[95m";
const std::string Colors::BRIGHT_CYAN = "\033[96m";
const std::string Colors::BRIGHT_WHITE = "\033[97m";
// ORANGE is not a standard ANSI color, use yellow as fallback
const std::string Colors::ORANGE = "\033[33m";
const std::string Colors::BRIGHT_ORANGE = "\033[33m";

const std::string Colors::BOLD_BLACK = "\033[1;30m";
const std::string Colors::BOLD_RED = "\033[1;31m";
const std::string Colors::BOLD_GREEN = "\033[1;32m";
const std::string Colors::BOLD_YELLOW = "\033[1;33m";
const std::string Colors::BOLD_BLUE = "\033[1;34m";
const std::string Colors::BOLD_MAGENTA = "\033[1;35m";
const std::string Colors::BOLD_CYAN = "\033[1;36m";
const std::string Colors::BOLD_WHITE = "\033[1;37m";

const std::string Colors::BG_BLACK = "\033[40m";
const std::string Colors::BG_RED = "\033[41m";
const std::string Colors::BG_GREEN = "\033[42m";
const std::string Colors::BG_YELLOW = "\033[43m";
const std::string Colors::BG_BLUE = "\033[44m";
const std::string Colors::BG_MAGENTA = "\033[45m";
const std::string Colors::BG_CYAN = "\033[46m";
const std::string Colors::BG_WHITE = "\033[47m";

// Zebra striping colors (256-color mode)
const std::string Colors::ZEBRA_EVEN = "\033[48;5;236m";  // Dark gray
const std::string Colors::ZEBRA_ODD = "\033[48;5;234m";   // Darker gray

class ThemeEngine {
private:
    enum class ColorMode { ALWAYS, AUTO, NEVER };
    enum class IconMode { ALWAYS, AUTO, NEVER };
    
    ColorMode color_mode_;
    IconMode icons_mode_;
    std::string theme_;
    bool is_terminal_;
    
    // File extension to icon mapping
    std::map<std::string, std::string> icon_map_;
    std::map<std::string, std::string> color_map_;
    
public:
    ThemeEngine() : color_mode_(ColorMode::AUTO), 
                    icons_mode_(IconMode::AUTO),
                    theme_("dark"),
                    is_terminal_(false) {
        initialize_default_theme();
    }
    
    void set_color_mode(int mode) {
        switch (mode) {
            case 0: color_mode_ = ColorMode::ALWAYS; break;
            case 1: color_mode_ = ColorMode::AUTO; break;
            case 2: color_mode_ = ColorMode::NEVER; break;
        }
    }
    
    void set_icons_mode(int mode) {
        switch (mode) {
            case 0: icons_mode_ = IconMode::ALWAYS; break;
            case 1: icons_mode_ = IconMode::AUTO; break;
            case 2: icons_mode_ = IconMode::NEVER; break;
        }
    }
    
    void set_color_mode(std::string mode) {
        if (mode == "always") color_mode_ = ColorMode::ALWAYS;
        else if (mode == "never") color_mode_ = ColorMode::NEVER;
        else color_mode_ = ColorMode::AUTO;
    }
    
    void set_icons_mode(std::string mode) {
        if (mode == "always") icons_mode_ = IconMode::ALWAYS;
        else if (mode == "never") icons_mode_ = IconMode::NEVER;
        else icons_mode_ = IconMode::AUTO;
    }
    
    void set_theme(const std::string& theme) {
        theme_ = theme;
    }
    
    void detect_terminal() {
        const char* term = std::getenv("TERM");
        is_terminal_ = term && std::string(term) != "dumb" && isatty(STDOUT_FILENO);
    }
    
    bool should_colorize() {
        if (color_mode_ == ColorMode::NEVER) return false;
        if (color_mode_ == ColorMode::ALWAYS) return true;
        return isatty(STDOUT_FILENO);
    }
    
    bool should_show_icons() {
        if (icons_mode_ == IconMode::NEVER) return false;
        if (icons_mode_ == IconMode::ALWAYS) return true;
        // Check if terminal supports icons
        return isatty(STDOUT_FILENO);
    }
    
    // Get color for a file based on its properties
    std::string get_color(const std::string& extension, bool is_dir, 
                         bool is_symlink, bool is_executable, 
                         bool is_hidden, bool is_socket = false,
                         bool is_pipe = false, bool broken_link = false) {
        if (!should_colorize()) return "";
        
        // Special colors for broken symlinks
        if (broken_link) return Colors::BRIGHT_RED;
        
        // Special colors for special files
        if (is_socket) return Colors::BRIGHT_MAGENTA;
        if (is_pipe) return Colors::BRIGHT_YELLOW;
        
        // Directories
        if (is_dir) {
            if (is_symlink) return Colors::CYAN;
            return Colors::BLUE;
        }
        
        // Symlinks
        if (is_symlink) return Colors::CYAN;
        
        // Executables
        if (is_executable) return Colors::GREEN;
        
        // Hidden files
        if (is_hidden) return Colors::BRIGHT_BLACK;
        
        // Check extension-based colors
        auto it = color_map_.find(extension);
        if (it != color_map_.end()) {
            return it->second;
        }
        
        return Colors::RESET;
    }
    
    // Get icon for a file based on its properties
    std::string get_icon(const std::string& extension, bool is_dir, 
                        bool is_symlink, bool is_executable,
                        bool is_socket = false, bool is_pipe = false) {
        if (!should_show_icons()) return "";
        
        // Special icons for special files
        if (is_socket) return "⚡";
        if (is_pipe) return "📘";
        
        // Directory icons
        if (is_dir) {
            if (is_symlink) return "🔗";
            return "📁";
        }
        
        // Symlink icon
        if (is_symlink) return "🔗";
        
        // Executable icon
        if (is_executable) return "⚙️";
        
        // Check extension-based icons
        auto it = icon_map_.find(extension);
        if (it != icon_map_.end()) {
            return it->second;
        }
        
        // Default file icon
        return "📄";
    }
    
    // Get permission string
    std::string get_permission_string(std::filesystem::perms perms) {
        std::string result;
        
        // Owner permissions
        result += (perms & std::filesystem::perms::owner_read) != std::filesystem::perms::none ? "r" : "-";
        result += (perms & std::filesystem::perms::owner_write) != std::filesystem::perms::none ? "w" : "-";
        result += (perms & std::filesystem::perms::owner_exec) != std::filesystem::perms::none ? "x" : "-";
        
        // Group permissions
        result += (perms & std::filesystem::perms::group_read) != std::filesystem::perms::none ? "r" : "-";
        result += (perms & std::filesystem::perms::group_write) != std::filesystem::perms::none ? "w" : "-";
        result += (perms & std::filesystem::perms::group_exec) != std::filesystem::perms::none ? "x" : "-";
        
        // Other permissions
        result += (perms & std::filesystem::perms::others_read) != std::filesystem::perms::none ? "r" : "-";
        result += (perms & std::filesystem::perms::others_write) != std::filesystem::perms::none ? "w" : "-";
        result += (perms & std::filesystem::perms::others_exec) != std::filesystem::perms::none ? "x" : "-";
        
        return result;
    }
    
    // Get file type character for classify mode
    std::string get_classify_char(bool is_dir, bool is_symlink, 
                                  bool is_executable, bool is_socket,
                                  bool is_pipe) {
        if (is_dir) return "/";
        if (is_symlink) return "@";
        if (is_socket) return "=";
        if (is_pipe) return "|";
        if (is_executable) return "*";
        return "";
    }
    
    // Get zebra background color for a row
    std::string get_zebra_color(int row) {
        if (!should_colorize()) return "";
        return (row % 2 == 0) ? Colors::ZEBRA_EVEN : Colors::ZEBRA_ODD;
    }
    
private:
    void initialize_default_theme() {
        // Initialize icon mapping
        icon_map_[".cpp"] = "C++";
        icon_map_[".hpp"] = "H++";
        icon_map_[".h"] = "H";
        icon_map_[".c"] = "C";
        icon_map_[".cc"] = "C++";
        icon_map_[".cs"] = "C#";
        icon_map_[".java"] = "☕";
        icon_map_[".py"] = "🐍";
        icon_map_[".js"] = "📜";
        icon_map_[".ts"] = "📘";
        icon_map_[".jsx"] = "⚛️";
        icon_map_[".tsx"] = "⚛️";
        icon_map_[".html"] = "🌐";
        icon_map_[".htm"] = "🌐";
        icon_map_[".css"] = "🎨";
        icon_map_[".scss"] = "🎨";
        icon_map_[".sass"] = "🎨";
        icon_map_[".json"] = "📋";
        icon_map_[".xml"] = "📃";
        icon_map_[".yaml"] = "📝";
        icon_map_[".yml"] = "📝";
        icon_map_[".md"] = "📖";
        icon_map_[".markdown"] = "📖";
        icon_map_[".txt"] = "📄";
        icon_map_[".pdf"] = "📕";
        icon_map_[".doc"] = "📘";
        icon_map_[".docx"] = "📘";
        icon_map_[".xls"] = "📗";
        icon_map_[".xlsx"] = "📗";
        icon_map_[".ppt"] = "📙";
        icon_map_[".pptx"] = "📙";
        icon_map_[".zip"] = "📦";
        icon_map_[".tar"] = "📦";
        icon_map_[".gz"] = "📦";
        icon_map_[".bz2"] = "📦";
        icon_map_[".xz"] = "📦";
        icon_map_[".7z"] = "📦";
        icon_map_[".rar"] = "📦";
        icon_map_[".jpg"] = "🖼️";
        icon_map_[".jpeg"] = "🖼️";
        icon_map_[".png"] = "🖼️";
        icon_map_[".gif"] = "🖼️";
        icon_map_[".bmp"] = "🖼️";
        icon_map_[".svg"] = "🖼️";
        icon_map_[".webp"] = "🖼️";
        icon_map_[".mp3"] = "🎵";
        icon_map_[".wav"] = "🎵";
        icon_map_[".flac"] = "🎵";
        icon_map_[".aac"] = "🎵";
        icon_map_[".ogg"] = "🎵";
        icon_map_[".mp4"] = "🎬";
        icon_map_[".avi"] = "🎬";
        icon_map_[".mkv"] = "🎬";
        icon_map_[".mov"] = "🎬";
        icon_map_[".wmv"] = "🎬";
        icon_map_[".webm"] = "🎬";
        icon_map_[".sh"] = "💻";
        icon_map_[".bash"] = "💻";
        icon_map_[".zsh"] = "💻";
        icon_map_[".fish"] = "🐟";
        icon_map_[".ps1"] = "💻";
        icon_map_[".exe"] = "💿";
        icon_map_[".dll"] = "💿";
        icon_map_[".so"] = "⚙️";
        icon_map_[".dylib"] = "⚙️";
        icon_map_[".a"] = "⚙️";
        icon_map_[".o"] = "⚙️";
        icon_map_[".class"] = "☕";
        icon_map_[".jar"] = "☕";
        icon_map_[".go"] = "🐹";
        icon_map_[".rs"] = "🦀";
        icon_map_[".rb"] = "💎";
        icon_map_[".php"] = "🐘";
        icon_map_[".swift"] = "🦅";
        icon_map_[".kt"] = "🦁";
        icon_map_[".kts"] = "🦁";
        icon_map_[".scala"] = "🌱";
        icon_map_[".clj"] = "🍃";
        icon_map_[".cljs"] = "🍃";
        icon_map_[".lua"] = "🌙";
        icon_map_[".r"] = "📊";
        icon_map_[".R"] = "📊";
        icon_map_[".sql"] = "🗃️";
        icon_map_[".db"] = "🗃️";
        icon_map_[".sqlite"] = "🗃️";
        icon_map_[".dockerfile"] = "🐳";
        icon_map_[".dockerignore"] = "🐳";
        icon_map_[".gitignore"] = "📛";
        icon_map_[".gitattributes"] = "📛";
        icon_map_[".gitmodules"] = "📛";
        icon_map_[".env"] = "🔒";
        icon_map_[".env.example"] = "🔒";
        icon_map_[".config"] = "⚙️";
        icon_map_[".conf"] = "⚙️";
        icon_map_[".cfg"] = "⚙️";
        icon_map_[".ini"] = "⚙️";
        icon_map_[".log"] = "📋";
        icon_map_[".bak"] = "💾";
        icon_map_[".backup"] = "💾";
        icon_map_[".old"] = "💾";
        icon_map_[".tmp"] = "🗑️";
        icon_map_[".temp"] = "🗑️";
        icon_map_[".swap"] = "🔄";
        icon_map_[".core"] = "💥";
        
        // Initialize color mapping
        color_map_[".cpp"] = Colors::BLUE;
        color_map_[".c"] = Colors::BLUE;
        color_map_[".h"] = Colors::YELLOW;
        color_map_[".hpp"] = Colors::YELLOW;
        color_map_[".py"] = Colors::YELLOW;
        color_map_[".js"] = Colors::YELLOW;
        color_map_[".ts"] = Colors::BLUE;
        color_map_[".java"] = Colors::RED;
        color_map_[".go"] = Colors::CYAN;
        color_map_[".rs"] = Colors::RED;
        color_map_[".rb"] = Colors::RED;
        color_map_[".php"] = Colors::MAGENTA;
        color_map_[".swift"] = Colors::ORANGE;
        color_map_[".kt"] = Colors::ORANGE;
        color_map_[".html"] = Colors::RED;
        color_map_[".css"] = Colors::BLUE;
        color_map_[".scss"] = Colors::MAGENTA;
        color_map_[".json"] = Colors::YELLOW;
        color_map_[".xml"] = Colors::ORANGE;
        color_map_[".yaml"] = Colors::RED;
        color_map_[".yml"] = Colors::RED;
        color_map_[".md"] = Colors::BLUE;
        color_map_[".txt"] = Colors::WHITE;
        color_map_[".pdf"] = Colors::RED;
        color_map_[".doc"] = Colors::BLUE;
        color_map_[".docx"] = Colors::BLUE;
        color_map_[".zip"] = Colors::RED;
        color_map_[".tar"] = Colors::RED;
        color_map_[".gz"] = Colors::RED;
        color_map_[".7z"] = Colors::RED;
        color_map_[".jpg"] = Colors::MAGENTA;
        color_map_[".jpeg"] = Colors::MAGENTA;
        color_map_[".png"] = Colors::MAGENTA;
        color_map_[".gif"] = Colors::MAGENTA;
        color_map_[".svg"] = Colors::MAGENTA;
        color_map_[".mp3"] = Colors::GREEN;
        color_map_[".wav"] = Colors::GREEN;
        color_map_[".mp4"] = Colors::MAGENTA;
        color_map_[".avi"] = Colors::MAGENTA;
        color_map_[".mkv"] = Colors::MAGENTA;
        color_map_[".sh"] = Colors::GREEN;
        color_map_[".bash"] = Colors::GREEN;
        color_map_[".exe"] = Colors::GREEN;
        color_map_[".dll"] = Colors::GREEN;
    }
};

// Global theme engine instance
extern ThemeEngine g_theme;

#endif // THEME_HPP
