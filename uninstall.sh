#!/bin/bash
# Interactive uninstallation script for li
# Enhanced directory listing tool
#
# Copyright (c) 2025 Lotus-OS Core
# Licensed under MIT License

set -e

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
CYAN='\033[0;36m'
BOLD='\033[1m'
NC='\033[0m' # No Color

# Configuration variables
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SYSTEM_BIN="/usr/local/bin/li"
SYSTEM_MAN="/usr/local/share/man/man1/li.1"
SYSTEM_BASH="/usr/share/bash-completion/completions/li"
SYSTEM_ZSH="/usr/share/zsh/site-functions/_li"
USER_BIN="${HOME}/.local/bin/li"
USER_MAN="${HOME}/.local/share/man/man1/li.1"
USER_BASH="${HOME}/.local/share/bash-completion/completions/li"
USER_ZSH="${HOME}/.local/share/zsh/site-functions/_li"
CONFIG_DIR="${HOME}/.config/li"

# Print functions
print_header() {
    echo ""
    echo -e "${RED}${BOLD}╔════════════════════════════════════════════════════════════╗${NC}"
    echo -e "${RED}${BOLD}║                                                            ║${NC}"
    echo -e "${RED}${BOLD}║                 Li Uninstallation Script                   ║${NC}"
    echo -e "${RED}${BOLD}║                                                            ║${NC}"
    echo -e "${RED}${BOLD}╚════════════════════════════════════════════════════════════╝${NC}"
    echo ""
}

print_step() {
    echo -e "${BLUE}[*]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[✓]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[!]${NC} $1"
}

print_error() {
    echo -e "${RED}[✗]${NC} $1"
}

print_info() {
    echo -e "${CYAN}[i]${NC} $1"
}

# Interactive prompt function
prompt_yes_no() {
    local prompt="$1"
    local default="${2:-n}"
    
    if [ "$default" = "y" ]; then
        local options="[Y/n]"
    else
        local options="[y/N]"
    fi
    
    while true; do
        echo -ne "${YELLOW}${prompt} ${options}: ${NC}"
        read -r response
        response=${response:-${default}}
        
        case "$response" in
            [Yy])
                return 0
                ;;
            [Nn])
                return 1
                ;;
            *)
                print_error "Please enter 'y' or 'n'"
                ;;
        esac
    done
}

# Check for root privileges
check_root() {
    print_step "Checking for root privileges..."
    
    if [ "$EUID" -ne 0 ]; then
        if prompt_yes_no "This uninstallation requires root privileges for system-wide removal. Continue with sudo?" "y"; then
            SUDO="sudo"
            print_info "Using sudo for uninstallation"
        else
            SUDO=""
            print_warning "System-wide files cannot be removed without sudo"
        fi
    else
        SUDO=""
        print_success "Running as root"
    fi
}

# Detect installation type
detect_installation() {
    print_step "Detecting installation..."
    
    local system_installed=false
    local user_installed=false
    
    # Check system-wide installation
    if [ -f "$SYSTEM_BIN" ]; then
        system_installed=true
        print_info "System-wide installation detected"
        print_info "  Binary: $SYSTEM_BIN"
    fi
    
    if [ -f "$SYSTEM_MAN" ]; then
        print_info "  Man page: $SYSTEM_MAN"
    fi
    
    # Check user installation
    if [ -f "$USER_BIN" ]; then
        user_installed=true
        print_info "User installation detected"
        print_info "  Binary: $USER_BIN"
    fi
    
    if [ -d "$CONFIG_DIR" ]; then
        print_info "  Config: $CONFIG_DIR"
    fi
    
    if [ "$system_installed" = false ] && [ "$user_installed" = false ]; then
        print_warning "No installation detected"
        
        if prompt_yes_no "Search for alternative locations?" "y"; then
            search_alternative_locations
        fi
    fi
    
    echo ""
}

# Search for alternative installation locations
search_alternative_locations() {
    print_step "Searching for li binary..."
    
    # Search in PATH
    local li_path
    li_path=$(command -v li 2>/dev/null || true)
    
    if [ -n "$li_path" ]; then
        print_info "Found in PATH: $li_path"
    fi
    
    # Search common locations
    local search_dirs=("/usr/bin" "/usr/local/bin" "${HOME}/.local/bin" "/opt")
    
    for dir in "${search_dirs[@]}"; do
        if [ -f "$dir/li" ]; then
            print_info "Found: $dir/li"
        fi
    done
    
    echo ""
}

# List files to be removed
list_files() {
    print_step "Files to be removed:"
    echo ""
    
    local files_removed=()
    
    # System-wide files
    if [ -f "$SYSTEM_BIN" ]; then
        echo -e "  ${GREEN}  $SYSTEM_BIN${NC}"
        files_removed+=("$SYSTEM_BIN")
    fi
    
    if [ -f "$SYSTEM_MAN" ]; then
        echo -e "  ${GREEN}  $SYSTEM_MAN${NC}"
        files_removed+=("$SYSTEM_MAN")
    fi
    
    if [ -f "$SYSTEM_BASH" ]; then
        echo -e "  ${GREEN}  $SYSTEM_BASH${NC}"
        files_removed+=("$SYSTEM_BASH")
    fi
    
    if [ -f "$SYSTEM_ZSH" ]; then
        echo -e "  ${GREEN}  $SYSTEM_ZSH${NC}"
        files_removed+=("$SYSTEM_ZSH")
    fi
    
    # User files
    if [ -f "$USER_BIN" ]; then
        echo -e "  ${GREEN}  $USER_BIN${NC}"
        files_removed+=("$USER_BIN")
    fi
    
    if [ -f "$USER_MAN" ]; then
        echo -e "  ${GREEN}  $USER_MAN${NC}"
        files_removed+=("$USER_MAN")
    fi
    
    if [ -f "$USER_BASH" ]; then
        echo -e "  ${GREEN}  $USER_BASH${NC}"
        files_removed+=("$USER_BASH")
    fi
    
    if [ -f "$USER_ZSH" ]; then
        echo -e "  ${GREEN}  $USER_ZSH${NC}"
        files_removed+=("$USER_ZSH")
    fi
    
    # Configuration
    if [ -d "$CONFIG_DIR" ]; then
        echo -e "  ${YELLOW}  $CONFIG_DIR/ (configuration)${NC}"
        files_removed+=("$CONFIG_DIR")
    fi
    
    echo ""
    
    if [ ${#files_removed[@]} -eq 0 ]; then
        print_warning "No files found to remove"
        return 1
    fi
    
    return 0
}

# Remove binary
remove_binary() {
    print_step "Removing binary..."
    
    local removed=false
    
    # System-wide binary
    if [ -f "$SYSTEM_BIN" ]; then
        if $SUDO rm -f "$SYSTEM_BIN"; then
            print_success "Removed $SYSTEM_BIN"
            removed=true
        else
            print_error "Failed to remove $SYSTEM_BIN"
        fi
    fi
    
    # User binary
    if [ -f "$USER_BIN" ]; then
        if rm -f "$USER_BIN"; then
            print_success "Removed $USER_BIN"
            removed=true
        else
            print_error "Failed to remove $USER_BIN"
        fi
    fi
    
    if [ "$removed" = false ]; then
        print_warning "No binary found to remove"
    fi
}

# Remove man page
remove_manpage() {
    print_step "Removing man page..."
    
    local removed=false
    
    if [ -f "$SYSTEM_MAN" ]; then
        if $SUDO rm -f "$SYSTEM_MAN"; then
            print_success "Removed $SYSTEM_MAN"
            removed=true
            
            # Update man database
            if command -v mandb &> /dev/null; then
                print_info "Updating man database..."
                $SUDO mandb -q 2>/dev/null || true
            fi
        else
            print_error "Failed to remove man page"
        fi
    fi
    
    if [ -f "$USER_MAN" ]; then
        if rm -f "$USER_MAN"; then
            print_success "Removed $USER_MAN"
            removed=true
        else
            print_error "Failed to remove user man page"
        fi
    fi
    
    if [ "$removed" = false ]; then
        print_warning "No man page found to remove"
    fi
}

# Remove shell completions
remove_completions() {
    print_step "Removing shell completions..."
    
    local removed=false
    
    # Bash completion
    if [ -f "$SYSTEM_BASH" ]; then
        if $SUDO rm -f "$SYSTEM_BASH"; then
            print_success "Removed bash completion"
            removed=true
        fi
    fi
    
    if [ -f "$USER_BASH" ]; then
        if rm -f "$USER_BASH"; then
            print_success "Removed user bash completion"
            removed=true
        fi
    fi
    
    # Zsh completion
    if [ -f "$SYSTEM_ZSH" ]; then
        if $SUDO rm -f "$SYSTEM_ZSH"; then
            print_success "Removed zsh completion"
            removed=true
        fi
    fi
    
    if [ -f "$USER_ZSH" ]; then
        if rm -f "$USER_ZSH"; then
            print_success "Removed user zsh completion"
            removed=true
        fi
    fi
    
    if [ "$removed" = false ]; then
        print_warning "No shell completions found to remove"
    fi
}

# Remove configuration
remove_config() {
    print_step "Removing configuration..."
    
    if [ -d "$CONFIG_DIR" ]; then
        if prompt_yes_no "Remove configuration directory?" "y"; then
            if rm -rf "$CONFIG_DIR"; then
                print_success "Removed $CONFIG_DIR"
            else
                print_error "Failed to remove configuration"
            fi
        else
            print_info "Configuration preserved at $CONFIG_DIR"
        fi
    else
        print_warning "No configuration found to remove"
    fi
}

# Remove build artifacts
remove_build_artifacts() {
    print_step "Removing build artifacts..."
    
    if [ -d "$SCRIPT_DIR/obj" ]; then
        if rm -rf "$SCRIPT_DIR/obj"; then
            print_success "Removed build directory"
        fi
    fi
    
    if [ -f "$SCRIPT_DIR/li" ]; then
        print_info "Binary in source directory preserved"
    fi
}

# Remove PATH from shell profile
remove_path_from_profile() {
    print_step "Updating shell profiles..."
    
    local modified=false
    
    # Update .bashrc
    if [ -f "$HOME/.bashrc" ]; then
        if grep -q "li installation" "$HOME/.bashrc" 2>/dev/null; then
            if prompt_yes_no "Remove li PATH entry from .bashrc?" "y"; then
                local temp_file
                temp_file=$(mktemp)
                
                # Remove li installation comments and PATH export
                grep -v -E "(# Li installation|export PATH=.*\.local/bin.*li)" "$HOME/.bashrc" > "$temp_file" 2>/dev/null || true
                
                if mv "$temp_file" "$HOME/.bashrc"; then
                    print_success "Updated .bashrc"
                    modified=true
                fi
            fi
        fi
    fi
    
    # Update .zshrc
    if [ -f "$HOME/.zshrc" ]; then
        if grep -q "li installation" "$HOME/.zshrc" 2>/dev/null; then
            if prompt_yes_no "Remove li PATH entry from .zshrc?" "y"; then
                local temp_file
                temp_file=$(mktemp)
                
                grep -v -E "(# Li installation|export PATH=.*\.local/bin.*li)" "$HOME/.zshrc" > "$temp_file" 2>/dev/null || true
                
                if mv "$temp_file" "$HOME/.zshrc"; then
                    print_success "Updated .zshrc"
                    modified=true
                fi
            fi
        fi
    fi
    
    if [ "$modified" = false ]; then
        print_info "No shell profiles needed updating"
    fi
}

# Verify removal
verify_removal() {
    print_step "Verifying removal..."
    
    local still_exists=false
    
    # Check binary
    if [ -f "$SYSTEM_BIN" ] || [ -f "$USER_BIN" ]; then
        print_warning "Binary still exists"
        still_exists=true
    fi
    
    # Check if li command still works
    if command -v li &> /dev/null; then
        print_warning "li command still in PATH"
        print_info "Location: $(command -v li)"
        still_exists=true
    fi
    
    if [ "$still_exists" = true ]; then
        print_warning "Some files may still exist. You may need to manually remove them."
    else
        print_success "All files removed successfully"
    fi
}

# Print summary
print_summary() {
    echo ""
    echo -e "${YELLOW}${BOLD}╔════════════════════════════════════════════════════════════╗${NC}"
    echo -e "${YELLOW}${BOLD}║                   Uninstallation Complete!                  ║${NC}"
    echo -e "${YELLOW}${BOLD}╚════════════════════════════════════════════════════════════╝${NC}"
    echo ""
    echo "Li has been uninstalled from your system."
    echo ""
    
    if prompt_yes_no "Restart your shell to clear PATH?" "n"; then
        exec "$SHELL"
    fi
}

# Main function
main() {
    print_header
    
    # Warning message
    echo -e "${BOLD}${RED}WARNING: This will remove li from your system!${NC}"
    echo ""
    echo "The following will be removed:"
    echo "  • Binary file"
    echo "  • Man page"
    echo "  • Shell completions"
    echo "  • Configuration files"
    echo ""
    
    if ! prompt_yes_no "Are you sure you want to continue?" "n"; then
        echo "Uninstallation cancelled."
        exit 0
    fi
    
    echo ""
    
    # Run uninstallation steps
    check_root
    detect_installation
    
    if ! list_files; then
        echo "Nothing to uninstall."
        exit 0
    fi
    
    echo ""
    
    if ! prompt_yes_no "Proceed with uninstallation?" "y"; then
        echo "Uninstallation cancelled."
        exit 0
    fi
    
    echo ""
    
    # Remove components
    remove_binary
    remove_manpage
    remove_completions
    remove_config
    remove_build_artifacts
    
    # Only update shell profile for user installation
    if [ -d "$HOME/.local" ]; then
        remove_path_from_profile
    fi
    
    verify_removal
    print_summary
}

# Run main function
main "$@"
