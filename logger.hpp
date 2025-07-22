#pragma once
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

class Logger {
public:
	enum Level { INFO, WARN, ERROR };

	static bool    enabled;
	static Level   minLevel;

	static void enable(Level lvl = INFO) {
		enabled  = true;
		minLevel = lvl;
	}

	static void disable() {
		enabled  = false;
	}

	template<typename... Args>
	static void info(Args&&... args) {
		log(INFO, std::forward<Args>(args)...);
	}

	template<typename... Args>
	static void warn(Args&&... args) {
		log(WARN, std::forward<Args>(args)...);
	}

	template<typename... Args>
	static void error(Args&&... args) {
		log(ERROR, std::forward<Args>(args)...);
	}

	template<typename... Args>
	static void log(Level level, Args&&... args) {
		if (!enabled || level < minLevel) return;

		// timestamp
		auto now = std::chrono::system_clock::now();
		auto tt  = std::chrono::system_clock::to_time_t(now);
		std::tm tm;
#if defined(_WIN32) || defined(_WIN64)
	localtime_s(&tm, &tt);
#else
	localtime_r(&tt, &tm);
#endif

		std::ostringstream header;
		header << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
		const char* level_str = level == INFO  ? "INFO" : level == WARN  ? "WARN" : "ERROR";

		// build the user message in one shot
		std::ostringstream body;
		(body << ... << std::forward<Args>(args));

		std::clog
		<< "[" << header.str() << "] "
		<< level_str << ": "
		<< body.str() << "\n";
	}
};

bool            Logger::enabled  = false;
Logger::Level   Logger::minLevel = Logger::INFO;