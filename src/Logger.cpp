//Logger.cpp
#include "Logger.h"

Logger::Logger(LogLevel log_level, const char* format) : log_level_(log_level){
    formatter_.setFormat(format);
};

void Logger::setLogLevel(LogLevel log_level) {
    log_level_ = log_level;
}

void Logger::setLogFormat(const String& format) {
    formatter_.setFormat(format);
}

void Logger::_log(LogLevel log_level, const char* file, int line, const char* function, char* buffer) {
    if (log_level_ > log_level) return;
    

    switch (log_level) {
        case Debug:
            log_(file, line, function, COLOR_CYAN, "[D]", buffer);
            break;
        case Info:
            log_(file, line, function, COLOR_GREEN, "[I]", buffer);
            break;
        case Warning:
            log_(file, line, function, COLOR_YELLOW, "[W]", buffer);
            break;
        case Error:
            log_(file, line, function, COLOR_RED, "[E]", buffer);
            break;
        case Critical:
            log_(file, line, function, COLOR_RED TEXT_BOLD, "[C]", buffer);
            break;
    }
    
};

void Logger::log_(const char* file, int line, const char* function, const char* color, const char* prefix, char* buffer) {
    String formatted_message = formatter_.format({
        {"time", getTime()},
        {"iso8601", getISO8601()},
        {"level", prefix},
        {"file", file},
        {"function", function},
        {"lineno", String(line)},
        {"message", buffer}
    });

    size_t color_length = strlen(color);
    size_t message_length = formatted_message.length();
    size_t reset_length = strlen(RESET);
    size_t total_length = color_length + message_length + reset_length + 2;
    char output_buffer[total_length];

    memcpy(output_buffer, color, color_length);
    memcpy(output_buffer + color_length, formatted_message.c_str(), message_length);
    memcpy(output_buffer + color_length + message_length, RESET, reset_length);
    memcpy(output_buffer + color_length + message_length + reset_length, "\r\n", 2);
    Serial.write(output_buffer, total_length);
}

String Logger::getTime() {
    //TODO: fazer a função retornar a hora atual
    char buffer[20];
    time_t now = time(nullptr);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));
    return String(buffer);
    
}

String Logger::getISO8601() {
    char                buffer[32];
    struct timeval      tv;
    int                 len;

    gettimeofday(&tv, nullptr);
    len = strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S", gmtime(&tv.tv_sec));
    snprintf(&buffer[len], sizeof(buffer) - len, ".%03ldZ", tv.tv_usec / 1000);
    return String(buffer);
}

void Logger::Formatter::setFormat(const String& format) {
    format_ = format;
}

String Logger::Formatter::format(const std::initializer_list<std::pair<const char*, String>>& values) {
    String formatted_message = format_;
    for (auto const & value : values) {
        formatted_message.replace("{" + String(value.first) + "}", value.second);
    }
    return formatted_message;
}
