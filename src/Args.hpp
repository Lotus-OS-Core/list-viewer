/*
 * Li - Enhanced Directory Listing Tool
 * Command Line Argument Parser
 * 
 * Copyright (c) 2025 Lotus-OS Core
 * Licensed under MIT License
 */

#ifndef ARGS_HPP
#define ARGS_HPP

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cctype>

struct Args {
    // Path arguments
    std::vector<std::string> paths;
    
    // Display options
    bool show_help = false;
    bool show_version = false;
    bool show_hidden = false;
    bool show_almost_all = false;
    bool long_format = false;
    bool one_per_line = false;
    bool omit_owner = false;
    bool omit_group = false;
    bool column_listing = true;
    bool across = false;
    bool dirs_first = true;
    bool classify = false;
    bool indicator_style = false;
    bool file_type = false;
    
    // Sorting options
    enum class SortBy { NAME, SIZE, TIME, EXTENSION, TYPE, NONE };
    SortBy sort_by = SortBy::NAME;
    bool reverse = false;
    bool group_dirs_first = true;
    
    // Display modes
    bool recursive = false;
    bool tree_mode = false;
    bool tree_with_sizes = false;
    bool zebra_mode = false;
    bool zebra_with_meta = false;
    bool table_mode = false;
    bool two_column_mode = false;
    bool table_with_meta = false;
    
    // Size and time options
    bool human_readable = false;
    bool si_units = false;
    enum class TimeStyle { FULL_ISO, LONG_ISO, ISO, RELATIVE };
    TimeStyle time_style = TimeStyle::LONG_ISO;
    uintmax_t block_size = 1024;
    
    // Information options
    bool show_inode = false;
    bool show_stats = false;
    bool dired_mode = false;
    
    // Visual options
    enum class IconMode { ALWAYS, AUTO, NEVER };
    IconMode icons_mode = IconMode::AUTO;
    enum class ColorMode { ALWAYS, AUTO, NEVER };
    ColorMode color_mode = ColorMode::AUTO;
    
    // Custom colors
    std::string dir_color;
    std::string file_color;
    
    // Git integration
    bool enable_git = true;
    bool disable_git = false;
    
    // Quoting and escaping
    enum class QuotingStyle { LITERAL, SHELL, SHELL_ALWAYS, SHELL_ESCAPE, ESCAPE, LOCALE, CLOCALE };
    QuotingStyle quoting_style = QuotingStyle::LITERAL;
    bool hide_control_chars = false;
    bool quote_name = false;
    bool escape_chars = false;
    bool show_control_chars = false;
    
    // Hyperlinks
    enum class HyperlinkMode { ALWAYS, AUTO, NEVER };
    HyperlinkMode hyperlink_mode = HyperlinkMode::AUTO;
    
    // Output formatting
    std::string format;
    int width = 0;
    
    // Configuration
    std::string config_file;
    
    // Parse command line arguments
    bool parse(int argc, char* argv[]) {
        // Skip program name
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            
            // Handle long options with -- prefix
            if (arg.size() > 2 && arg[0] == '-' && arg[1] == '-') {
                size_t eq_pos = arg.find('=');
                std::string long_opt = (eq_pos != std::string::npos) ? arg.substr(2, eq_pos - 2) : arg.substr(2);
                std::string opt_value = (eq_pos != std::string::npos) ? arg.substr(eq_pos + 1) : "";
                
                if (long_opt == "help") {
                    show_help = true;
                    continue;
                }
                if (long_opt == "version") {
                    show_version = true;
                    continue;
                }
                if (long_opt == "config") {
                    if (!opt_value.empty()) {
                        config_file = opt_value;
                    } else if (i + 1 < argc) {
                        config_file = argv[++i];
                    }
                    continue;
                }
                if (long_opt == "all") {
                    show_hidden = true;
                    continue;
                }
                if (long_opt == "almost-all") {
                    show_almost_all = true;
                    continue;
                }
                if (long_opt == "long") {
                    long_format = true;
                    continue;
                }
                if (long_opt == "reverse") {
                    reverse = true;
                    continue;
                }
                if (long_opt == "recursive") {
                    recursive = true;
                    continue;
                }
                if (long_opt == "tree") {
                    tree_mode = true;
                    recursive = true;
                    continue;
                }
                if (long_opt == "table") {
                    table_mode = true;
                    continue;
                }
                if (long_opt == "two-column") {
                    two_column_mode = true;
                    continue;
                }
                if (long_opt == "table-meta") {
                    table_mode = true;
                    table_with_meta = true;
                    continue;
                }
                if (long_opt == "dirs-first" || long_opt == "group-directories-first") {
                    dirs_first = true;
                    group_dirs_first = true;
                    continue;
                }
                if (long_opt == "classify") {
                    classify = true;
                    continue;
                }
                if (long_opt == "hide-control-chars") {
                    hide_control_chars = true;
                    continue;
                }
                if (long_opt == "quote-name") {
                    quote_name = true;
                    continue;
                }
                if (long_opt == "escape") {
                    escape_chars = true;
                    continue;
                }
                if (long_opt == "show-control-chars") {
                    show_control_chars = true;
                    continue;
                }
                if (long_opt == "inode") {
                    show_inode = true;
                    continue;
                }
                if (long_opt == "dired") {
                    dired_mode = true;
                    continue;
                }
                if (long_opt == "human-readable") {
                    human_readable = true;
                    continue;
                }
                if (long_opt == "git") {
                    enable_git = true;
                    disable_git = false;
                    continue;
                }
                if (long_opt == "no-git") {
                    enable_git = false;
                    disable_git = true;
                    continue;
                }
                if (long_opt == "stats") {
                    show_stats = true;
                    continue;
                }
                if (long_opt == "no-icons") {
                    icons_mode = IconMode::NEVER;
                    continue;
                }
                if (long_opt == "icons") {
                    if (!opt_value.empty()) {
                        if (opt_value == "always") icons_mode = IconMode::ALWAYS;
                        else if (opt_value == "auto") icons_mode = IconMode::AUTO;
                        else if (opt_value == "never") icons_mode = IconMode::NEVER;
                    } else if (i + 1 < argc) {
                        std::string value = argv[++i];
                        if (value == "always") icons_mode = IconMode::ALWAYS;
                        else if (value == "auto") icons_mode = IconMode::AUTO;
                        else if (value == "never") icons_mode = IconMode::NEVER;
                    }
                    continue;
                }
                if (long_opt == "color") {
                    if (!opt_value.empty()) {
                        if (opt_value == "always") color_mode = ColorMode::ALWAYS;
                        else if (opt_value == "auto") color_mode = ColorMode::AUTO;
                        else if (opt_value == "never") color_mode = ColorMode::NEVER;
                    } else if (i + 1 < argc) {
                        std::string value = argv[++i];
                        if (value == "always") color_mode = ColorMode::ALWAYS;
                        else if (value == "auto") color_mode = ColorMode::AUTO;
                        else if (value == "never") color_mode = ColorMode::NEVER;
                    }
                    continue;
                }
                if (long_opt == "color-dirs") {
                    if (!opt_value.empty()) dir_color = opt_value;
                    else if (i + 1 < argc) dir_color = argv[++i];
                    continue;
                }
                if (long_opt == "color-files") {
                    if (!opt_value.empty()) file_color = opt_value;
                    else if (i + 1 < argc) file_color = argv[++i];
                    continue;
                }
                if (long_opt == "time-style") {
                    if (!opt_value.empty()) {
                        if (opt_value == "full-iso") time_style = TimeStyle::FULL_ISO;
                        else if (opt_value == "long-iso") time_style = TimeStyle::LONG_ISO;
                        else if (opt_value == "iso") time_style = TimeStyle::ISO;
                        else if (opt_value == "relative") time_style = TimeStyle::RELATIVE;
                    } else if (i + 1 < argc) {
                        std::string value = argv[++i];
                        if (value == "full-iso") time_style = TimeStyle::FULL_ISO;
                        else if (value == "long-iso") time_style = TimeStyle::LONG_ISO;
                        else if (value == "iso") time_style = TimeStyle::ISO;
                        else if (value == "relative") time_style = TimeStyle::RELATIVE;
                    }
                    continue;
                }
                if (long_opt == "block-size") {
                    if (!opt_value.empty()) block_size = parse_block_size(opt_value);
                    else if (i + 1 < argc) block_size = parse_block_size(argv[++i]);
                    continue;
                }
                if (long_opt == "quoting-style") {
                    if (!opt_value.empty()) {
                        if (opt_value == "literal") quoting_style = QuotingStyle::LITERAL;
                        else if (opt_value == "shell") quoting_style = QuotingStyle::SHELL;
                        else if (opt_value == "shell-always") quoting_style = QuotingStyle::SHELL_ALWAYS;
                        else if (opt_value == "shell-escape") quoting_style = QuotingStyle::SHELL_ESCAPE;
                        else if (opt_value == "escape") quoting_style = QuotingStyle::ESCAPE;
                        else if (opt_value == "locale") quoting_style = QuotingStyle::LOCALE;
                        else if (opt_value == "clocale") quoting_style = QuotingStyle::CLOCALE;
                    } else if (i + 1 < argc) {
                        std::string value = argv[++i];
                        if (value == "literal") quoting_style = QuotingStyle::LITERAL;
                        else if (value == "shell") quoting_style = QuotingStyle::SHELL;
                        else if (value == "shell-always") quoting_style = QuotingStyle::SHELL_ALWAYS;
                        else if (value == "shell-escape") quoting_style = QuotingStyle::SHELL_ESCAPE;
                        else if (value == "escape") quoting_style = QuotingStyle::ESCAPE;
                        else if (value == "locale") quoting_style = QuotingStyle::LOCALE;
                        else if (value == "clocale") quoting_style = QuotingStyle::CLOCALE;
                    }
                    continue;
                }
                if (long_opt == "indicator-style") {
                    if (!opt_value.empty()) {
                        if (opt_value == "none") {
                            classify = false;
                            indicator_style = false;
                        } else if (opt_value == "slash") {
                            classify = false;
                            indicator_style = true;
                        } else if (opt_value == "file-type") {
                            file_type = true;
                        } else if (opt_value == "classify") {
                            classify = true;
                        }
                    } else if (i + 1 < argc) {
                        std::string value = argv[++i];
                        if (value == "none") {
                            classify = false;
                            indicator_style = false;
                        } else if (value == "slash") {
                            classify = false;
                            indicator_style = true;
                        } else if (value == "file-type") {
                            file_type = true;
                        } else if (value == "classify") {
                            classify = true;
                        }
                    }
                    continue;
                }
                if (long_opt == "format") {
                    if (!opt_value.empty()) {
                        format = opt_value;
                        if (format == "across" || format == "commas" || format == "horizontal") {
                            across = true;
                            column_listing = true;
                        } else if (format == "long") {
                            long_format = true;
                        } else if (format == "single-column" || format == "verbose") {
                            one_per_line = true;
                            column_listing = false;
                        } else if (format == "vertical") {
                            column_listing = true;
                        }
                    } else if (i + 1 < argc) {
                        format = argv[++i];
                        if (format == "across" || format == "commas" || format == "horizontal") {
                            across = true;
                            column_listing = true;
                        } else if (format == "long") {
                            long_format = true;
                        } else if (format == "single-column" || format == "verbose") {
                            one_per_line = true;
                            column_listing = false;
                        } else if (format == "vertical") {
                            column_listing = true;
                        }
                    }
                    continue;
                }
                if (long_opt == "width") {
                    if (!opt_value.empty()) width = std::stoi(opt_value);
                    else if (i + 1 < argc) width = std::stoi(argv[++i]);
                    continue;
                }
                if (long_opt == "hyperlink") {
                    if (!opt_value.empty()) {
                        if (opt_value == "always") hyperlink_mode = HyperlinkMode::ALWAYS;
                        else if (opt_value == "auto") hyperlink_mode = HyperlinkMode::AUTO;
                        else if (opt_value == "never") hyperlink_mode = HyperlinkMode::NEVER;
                    } else if (i + 1 < argc) {
                        std::string value = argv[++i];
                        if (value == "always") hyperlink_mode = HyperlinkMode::ALWAYS;
                        else if (value == "auto") hyperlink_mode = HyperlinkMode::AUTO;
                        else if (value == "never") hyperlink_mode = HyperlinkMode::NEVER;
                    }
                    continue;
                }
                if (long_opt == "sort") {
                    if (!opt_value.empty()) {
                        if (opt_value == "name") sort_by = SortBy::NAME;
                        else if (opt_value == "size") sort_by = SortBy::SIZE;
                        else if (opt_value == "time") sort_by = SortBy::TIME;
                        else if (opt_value == "extension") sort_by = SortBy::EXTENSION;
                        else if (opt_value == "type") sort_by = SortBy::TYPE;
                    } else if (i + 1 < argc) {
                        std::string value = argv[++i];
                        if (value == "name") sort_by = SortBy::NAME;
                        else if (value == "size") sort_by = SortBy::SIZE;
                        else if (value == "time") sort_by = SortBy::TIME;
                        else if (value == "extension") sort_by = SortBy::EXTENSION;
                        else if (value == "type") sort_by = SortBy::TYPE;
                    }
                    continue;
                }
                
                // Unknown long option
                std::cerr << "li: unrecognized option '--" << long_opt << "'\n";
                return false;
            }
            
            // Handle short options (may be clustered)
            if (arg.size() > 1 && arg[0] == '-' && arg[1] != '-') {
                // Process each character in the cluster
                size_t j = 1;
                while (j < arg.size()) {
                    char c = arg[j];
                    
                    // Check if this option takes an argument
                    if (c == 's' || c == 'c') {
                        // Get the value (either attached like -sname or next argument)
                        std::string value;
                        if (j + 1 < arg.size()) {
                            // Value is attached (e.g., -sname)
                            value = arg.substr(j + 1);
                            j = arg.size(); // Done processing this cluster
                        } else if (i + 1 < argc) {
                            // Value is next argument
                            value = argv[++i];
                            j = arg.size();
                        } else {
                            std::cerr << "li: option requires argument -- '" << c << "'\n";
                            return false;
                        }
                        
                        if (c == 's') {
                            // Sort option
                            if (value == "name") sort_by = SortBy::NAME;
                            else if (value == "size") sort_by = SortBy::SIZE;
                            else if (value == "time") sort_by = SortBy::TIME;
                            else if (value == "extension") sort_by = SortBy::EXTENSION;
                            else if (value == "type") sort_by = SortBy::TYPE;
                        } else if (c == 'c') {
                            // Config file
                            config_file = value;
                        }
                        break; // Done with this cluster
                    }
                    
                    // Handle boolean flags
                    switch (c) {
                        case 'h':
                            // -h is human-readable (ls compatibility), --help is help
                            human_readable = true;
                            break;
                        case 'v':
                            show_version = true;
                            break;
                        case 'a':
                            show_hidden = true;
                            break;
                        case 'A':
                            show_almost_all = true;
                            break;
                        case 'l':
                            long_format = true;
                            break;
                        case '1':
                            one_per_line = true;
                            column_listing = false;
                            break;
                        case 'g':
                            long_format = true;
                            omit_owner = true;
                            break;
                        case 'o':
                            long_format = true;
                            omit_group = true;
                            break;
                        case 'C':
                            column_listing = true;
                            break;
                        case 'x':
                            across = true;
                            column_listing = true;
                            break;
                        case 't':
                            sort_by = SortBy::TIME;
                            break;
                        case 'S':
                            sort_by = SortBy::SIZE;
                            break;
                        case 'X':
                            sort_by = SortBy::EXTENSION;
                            break;
                        case 'r':
                            reverse = true;
                            break;
                        case 'R':
                            recursive = true;
                            break;
                        case 'k':
                            tree_mode = true;
                            recursive = true;
                            break;
                        case 'K':
                            tree_mode = true;
                            tree_with_sizes = true;
                            recursive = true;
                            break;
                        case 'z':
                            zebra_mode = true;
                            long_format = true;
                            break;
                        case 'Z':
                            zebra_mode = true;
                            zebra_with_meta = true;
                            long_format = true;
                            break;
                        case 'n':
                            table_mode = true;
                            break;
                        case 'N':
                            two_column_mode = true;
                            break;
                        case 'T':
                            table_mode = true;
                            table_with_meta = true;
                            break;
                        case 'd':
                            dirs_first = true;
                            group_dirs_first = true;
                            break;
                        case 'F':
                            classify = true;
                            break;
                        case 'f':
                            show_hidden = true;
                            sort_by = SortBy::NONE;
                            long_format = false;
                            break;
                        case 'q':
                            hide_control_chars = true;
                            break;
                        case 'Q':
                            quote_name = true;
                            break;
                        case 'b':
                            escape_chars = true;
                            break;
                        case 'P':
                            show_control_chars = true;
                            break;
                        case 'i':
                            show_inode = true;
                            break;
                        case 'D':
                            dired_mode = true;
                            break;
                        case 'H':
                            human_readable = true;
                            break;
                        default:
                            std::cerr << "li: unrecognized option -- '" << c << "'\n";
                            return false;
                    }
                    ++j;
                }
                continue;
            }
            
            // Handle paths (not starting with -)
            if (!arg.empty() && arg[0] != '-') {
                paths.push_back(arg);
                continue;
            }
            
            // Unknown option
            std::cerr << "li: unrecognized option '" << arg << "'\n";
            return false;
        }
        
        return true;
    }
    
    // Parse block size string (e.g., "1K", "1M", "1G")
    uintmax_t parse_block_size(const std::string& size_str) {
        if (size_str.empty()) return 1024;
        
        std::string num_part;
        std::string suffix;
        
        for (size_t i = 0; i < size_str.size(); ++i) {
            if (std::isdigit(size_str[i])) {
                num_part += size_str[i];
            } else {
                suffix = size_str.substr(i);
                break;
            }
        }
        
        if (num_part.empty()) return 1024;
        
        uintmax_t value = std::stoull(num_part);
        char unit = std::toupper(suffix.empty() ? '\0' : suffix[0]);
        
        switch (unit) {
            case 'K': return value * 1000;  // KB
            case 'M': return value * 1000 * 1000;  // MB
            case 'G': return value * 1000 * 1000 * 1000;  // GB
            case 'T': return value * 1000ULL * 1000 * 1000 * 1000;  // TB
            case 'P': return value * 1000ULL * 1000 * 1000 * 1000 * 1000;  // PB
            default:  return 1024;  // Default to 1K
        }
    }
    
    // Apply configuration settings
    void apply_config(const struct Config& config) {
        // Only apply if not set by command line (simple approach)
        (void)config; // Suppress unused warning
    }
};

#endif // ARGS_HPP
