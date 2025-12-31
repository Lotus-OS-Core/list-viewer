/*
 * Li - Enhanced Directory Listing Tool
 * Utility Functions
 * 
 * Copyright (c) 2025 Lotus-OS Core
 * Licensed under MIT License
 */

#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <regex>
#include <sys/ioctl.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <vector>
#include <algorithm>
#include <cctype>
#include <random>
#include <ctime>

class Utils {
public:
    // Get terminal width
    static int get_terminal_width() {
        struct winsize w;
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0) {
            return w.ws_col > 0 ? w.ws_col : 80;
        }
        return 80;
    }
    
    // Get username from uid
    static std::string get_username(uid_t uid) {
        struct passwd* pwd = getpwuid(uid);
        if (pwd != nullptr) {
            return std::string(pwd->pw_name);
        }
        return std::to_string(uid);
    }
    
    // Get groupname from gid
    static std::string get_groupname(gid_t gid) {
        struct group* grp = getgrgid(gid);
        if (grp != nullptr) {
            return std::string(grp->gr_name);
        }
        return std::to_string(gid);
    }
    
    // Format file size with units
    static std::string format_size(uintmax_t size, bool human_readable = true, bool si = false) {
        if (!human_readable) {
            return std::to_string(size);
        }
        
        static const char* units_si[] = {"B", "k", "M", "G", "T", "P"};
        static const char* units_bin[] = {"B", "K", "M", "G", "T", "P"};
        const char** units = si ? units_si : units_bin;
        double base = si ? 1000.0 : 1024.0;
        
        double value = static_cast<double>(size);
        int unit = 0;
        
        while (value >= base && unit < 5) {
            value /= base;
            unit++;
        }
        
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << value << units[unit];
        return oss.str();
    }
    
    // Format time difference
    static std::string format_time_diff(const std::chrono::system_clock::time_point& time) {
        auto now = std::chrono::system_clock::now();
        auto diff = now - time;
        
        auto days = std::chrono::duration_cast<std::chrono::days>(diff);
        auto hours = std::chrono::duration_cast<std::chrono::hours>(diff);
        auto minutes = std::chrono::duration_cast<std::chrono::minutes>(diff);
        
        if (days.count() > 365) {
            return format_date(time, "%Y-%m-%d");
        } else if (days.count() > 0) {
            return format_date(time, "%b %d");
        } else if (hours.count() > 0) {
            return std::to_string(hours.count()) + " hours ago";
        } else if (minutes.count() > 0) {
            return std::to_string(minutes.count()) + " minutes ago";
        } else {
            return "just now";
        }
    }
    
    // Format date
    static std::string format_date(const std::chrono::system_clock::time_point& time, 
                                    const std::string& format) {
        std::time_t t = std::chrono::system_clock::to_time_t(time);
        std::tm* tm = std::localtime(&t);
        
        std::ostringstream oss;
        oss << std::put_time(tm, format.c_str());
        return oss.str();
    }
    
    // Escape special characters for display
    static std::string escape_string(const std::string& str) {
        std::string result;
        for (char c : str) {
            if (c == '\033') {
                result += "\\e";
            } else if (c == '\n') {
                result += "\\n";
            } else if (c == '\t') {
                result += "\\t";
            } else if (c < 32 || c >= 127) {
                result += "\\x" + to_hex(c);
            } else {
                result += c;
            }
        }
        return result;
    }
    
    // Quote string for shell
    static std::string quote_string(const std::string& str) {
        std::string result;
        bool needs_quotes = false;
        
        for (char c : str) {
            if (c == ' ' || c == '\t' || c == '\n' || c == '"' || 
                c == '\\' || c == '$' || c == '`' || c == '!') {
                needs_quotes = true;
            }
        }
        
        if (needs_quotes) {
            result = "\"";
            for (char c : str) {
                if (c == '"' || c == '\\' || c == '$' || c == '`') {
                    result += "\\";
                }
                result += c;
            }
            result += "\"";
        } else {
            result = str;
        }
        
        return result;
    }
    
    // Truncate string with ellipsis
    static std::string truncate(const std::string& str, size_t max_len) {
        if (str.length() <= max_len) {
            return str;
        }
        return str.substr(0, max_len - 1) + "…";
    }
    
    // Pad string
    static std::string pad(const std::string& str, size_t width, char pad_char = ' ') {
        if (str.length() >= width) {
            return str.substr(0, width);
        }
        return str + std::string(width - str.length(), pad_char);
    }
    
    // Pad string on left
    static std::string pad_left(const std::string& str, size_t width, char pad_char = ' ') {
        if (str.length() >= width) {
            return str.substr(0, width);
        }
        return std::string(width - str.length(), pad_char) + str;
    }
    
    // Split string by delimiter
    static std::vector<std::string> split(const std::string& str, char delimiter) {
        std::vector<std::string> tokens;
        std::stringstream ss(str);
        std::string token;
        
        while (std::getline(ss, token, delimiter)) {
            tokens.push_back(token);
        }
        
        return tokens;
    }
    
    // Trim whitespace
    static std::string trim(const std::string& str) {
        size_t start = str.find_first_not_of(" \t\n\r");
        if (start == std::string::npos) return "";
        
        size_t end = str.find_last_not_of(" \t\n\r");
        return str.substr(start, end - start + 1);
    }
    
    // Convert to lowercase
    static std::string to_lower(const std::string& str) {
        std::string result = str;
        std::transform(result.begin(), result.end(), result.begin(),
            [](unsigned char c) { return std::tolower(c); });
        return result;
    }
    
    // Convert to uppercase
    static std::string to_upper(const std::string& str) {
        std::string result = str;
        std::transform(result.begin(), result.end(), result.begin(),
            [](unsigned char c) { return std::toupper(c); });
        return result;
    }
    
    // Check if string starts with prefix
    static bool starts_with(const std::string& str, const std::string& prefix) {
        if (str.length() < prefix.length()) {
            return false;
        }
        return str.compare(0, prefix.length(), prefix) == 0;
    }
    
    // Check if string ends with suffix
    static bool ends_with(const std::string& str, const std::string& suffix) {
        if (str.length() < suffix.length()) {
            return false;
        }
        return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
    }
    
    // Replace all occurrences
    static std::string replace_all(const std::string& str, const std::string& from, 
                                    const std::string& to) {
        if (from.empty()) return str;
        
        std::string result = str;
        size_t pos = 0;
        
        while ((pos = result.find(from, pos)) != std::string::npos) {
            result.replace(pos, from.length(), to);
            pos += to.length();
        }
        
        return result;
    }
    
    // Generate random string
    static std::string random_string(size_t length) {
        static const char charset[] = 
            "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
        static std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
        static std::uniform_int_distribution<size_t> dist(0, sizeof(charset) - 2);
        
        std::string result;
        result.reserve(length);
        
        for (size_t i = 0; i < length; ++i) {
            result += charset[dist(rng)];
        }
        
        return result;
    }
    
    // Get file extension
    static std::string get_extension(const std::string& filename) {
        size_t pos = filename.find_last_of('.');
        if (pos == std::string::npos || pos == 0) {
            return "";
        }
        return filename.substr(pos);
    }
    
    // Check if file matches pattern
    static bool matches_pattern(const std::string& filename, const std::string& pattern) {
        // Simple wildcard matching
        if (pattern == "*") return true;
        if (pattern == "**") return true;
        
        // Convert pattern to regex-like matching
        std::string regex_pattern = pattern;
        
        // Escape special regex characters
        regex_pattern = replace_all(regex_pattern, ".", "\\.");
        regex_pattern = replace_all(regex_pattern, "*", ".*");
        regex_pattern = replace_all(regex_pattern, "?", ".");
        
        try {
            std::regex re(regex_pattern, std::regex::ECMAScript);
            return std::regex_match(filename, re);
        } catch (...) {
            // Fall back to simple substring check
            return filename.find(pattern) != std::string::npos;
        }
    }
    
    // Get MIME type (simplified)
    static std::string get_mime_type(const std::string& filename) {
        std::string ext = to_lower(get_extension(filename));
        
        // Text files
        if (ext == ".txt" || ext == ".md" || ext == ".markdown" || 
            ext == ".html" || ext == ".htm" || ext == ".css" ||
            ext == ".js" || ext == ".json" || ext == ".xml" ||
            ext == ".yaml" || ext == ".yml" || ext == ".csv") {
            return "text";
        }
        
        // Images
        if (ext == ".jpg" || ext == ".jpeg" || ext == ".png" ||
            ext == ".gif" || ext == ".bmp" || ext == ".svg" ||
            ext == ".webp" || ext == ".ico") {
            return "image";
        }
        
        // Audio
        if (ext == ".mp3" || ext == ".wav" || ext == ".flac" ||
            ext == ".aac" || ext == ".ogg" || ext == ".m4a") {
            return "audio";
        }
        
        // Video
        if (ext == ".mp4" || ext == ".avi" || ext == ".mkv" ||
            ext == ".mov" || ext == ".wmv" || ext == ".webm") {
            return "video";
        }
        
        // Archives
        if (ext == ".zip" || ext == ".tar" || ext == ".gz" ||
            ext == ".bz2" || ext == ".xz" || ext == ".7z" ||
            ext == ".rar") {
            return "archive";
        }
        
        // Code
        if (ext == ".c" || ext == ".cpp" || ext == ".h" ||
            ext == ".py" || ext == ".java" || ext == ".js" ||
            ext == ".go" || ext == ".rs" || ext == ".rb") {
            return "code";
        }
        
        return "application";
    }
    
private:
    static std::string to_hex(char c) {
        static const char hex[] = "0123456789ABCDEF";
        std::string result;
        result += hex[(c >> 4) & 0xF];
        result += hex[c & 0xF];
        return result;
    }
};

#endif // UTILS_HPP
