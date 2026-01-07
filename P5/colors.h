#ifndef COLORS_H
#define COLORS_H

#include <string>

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"
#define WHITE   "\033[37m"

#define BOLD_RED     "\033[1;31m"
#define BOLD_GREEN   "\033[1;32m"
#define BOLD_YELLOW  "\033[1;33m"
#define BOLD_BLUE    "\033[1;34m"
#define BOLD_CYAN    "\033[1;36m"
#define BOLD_MAGENTA "\033[1;35m"
#define BOLD_WHITE   "\033[1;37m"

#define UNDERLINE     "\033[4m"
#define REVERSED      "\033[7m"
#define BOLD          "\033[1m"


static const std::string LOG_ERROR   = std::string(" [") + BOLD_RED     + "ERROR"   + RESET + "] ";
static const std::string LOG_TIME    = std::string(" [") + BOLD_GREEN + UNDERLINE   + "TIME"    + RESET + "] ";
static const std::string LOG_INFO    = std::string(" [") + BOLD_BLUE    + "INFO"    + RESET + "] ";
static const std::string LOG_DEBUG   = std::string(" [") + BOLD_MAGENTA + "DEBUG"   + RESET + "] ";
static const std::string LOG_SUCCESS = std::string(" [") + BOLD_GREEN   + "SUCCESS" + RESET + "] ";
static const std::string LOG_WARM = std::string(" [") + BOLD_YELLOW   + "WARMING" + RESET + "] ";
static const std::string LOG_PARALLEL   = std::string(" [") + BOLD_CYAN    + "PARALLEL"   + RESET + "] ";
static const std::string LOG_SEQUENTIAL = std::string(" [") + BOLD_YELLOW  + "SEQUENTIAL" + RESET + "] ";
static const std::string LOG_PARAM = std::string(" [") + BOLD_BLUE + UNDERLINE + "PARAM" + RESET + "] ";

#endif // COLORS_H
