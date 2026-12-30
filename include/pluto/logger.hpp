/*
* Copyright (c) 2024 Stephen O Driscoll
*
* Distributed under the MIT License (See accompanying file LICENSE)
* Official repository: https://github.com/Stephen-ODriscoll/PlutoUtils
*/

#ifndef PLUTO_UTILS_LOGGER_HPP
#define PLUTO_UTILS_LOGGER_HPP

#include <map>
#include <list>
#include <mutex>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <string>
#include <thread>
#include <cstdarg>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <utility>
#include <functional>
#include <condition_variable>

#include "filesystem.hpp"
#include "platform.hpp"

#if PLUTO_UTILS_HAS_FORMAT
#include <format>
#endif

#if PLUTO_UTILS_HAS_SOURCE_LOCATION
#include <source_location>
#endif

// Configurable with macros
#ifndef PLUTO_LOGGER_CLOCK_TYPE
#define PLUTO_LOGGER_CLOCK_TYPE std::chrono::system_clock
#endif

#ifndef PLUTO_LOGGER_HIDE_SOURCE_INFO
#define PLUTO_LOGGER_HIDE_SOURCE_INFO 0 // Define as 1 or 0
#endif

#if PLUTO_LOGGER_HIDE_SOURCE_INFO
#ifndef PLUTO_LOGGER_SOURCE_INFO_ARGS
#define PLUTO_LOGGER_SOURCE_INFO_ARGS "", 0, ""
#endif
#else
#ifndef PLUTO_LOGGER_SOURCE_INFO_ARGS
#define PLUTO_LOGGER_SOURCE_INFO_ARGS __FILE__, __LINE__, __func__
#endif
#endif

// Configurable with macros or setters
#ifndef PLUTO_LOGGER_INITIAL_LEVEL
#define PLUTO_LOGGER_INITIAL_LEVEL pluto::log_level::verbose
#endif

#ifndef PLUTO_LOGGER_INITIAL_CREATE_DIRS
#define PLUTO_LOGGER_INITIAL_CREATE_DIRS true
#endif

#ifndef PLUTO_LOGGER_INITIAL_WRITE_HEADER
#define PLUTO_LOGGER_INITIAL_WRITE_HEADER true
#endif

#ifndef PLUTO_LOGGER_INITIAL_FILE_ROTATION_SIZE
#define PLUTO_LOGGER_INITIAL_FILE_ROTATION_SIZE 0 // 0 means no rotation (in bytes)
#endif

#ifndef PLUTO_LOGGER_INITIAL_FILE_ROTATION_LIMIT
#define PLUTO_LOGGER_INITIAL_FILE_ROTATION_LIMIT 1
#endif

#ifndef PLUTO_LOGGER_INITIAL_BUFFER_MAX_SIZE
#define PLUTO_LOGGER_INITIAL_BUFFER_MAX_SIZE 0 // 0 means unlimited
#endif

#ifndef PLUTO_LOGGER_INITIAL_BUFFER_FLUSH_SIZE
#define PLUTO_LOGGER_INITIAL_BUFFER_FLUSH_SIZE 1
#endif

#ifndef PLUTO_LOGGER_INITIAL_HEADER_WRITER
#define PLUTO_LOGGER_INITIAL_HEADER_WRITER nullptr
#endif

#ifndef PLUTO_LOGGER_INITIAL_LOG_WRITER
#define PLUTO_LOGGER_INITIAL_LOG_WRITER nullptr
#endif

#define PLUTO_LOG_WRITE_WITH(logger, file, level, ...) \
    do \
    { \
        if (logger.should_log(level)) \
        { \
            logger.write(file, level, { PLUTO_LOGGER_SOURCE_INFO_ARGS }, __VA_ARGS__); \
        } \
    } \
    while(false)

#define PLUTO_LOG_WRITE(file, level, ...) PLUTO_LOG_WRITE_WITH(pluto::logger::instance(), file, level, __VA_ARGS__)

#define PLUTO_LOG_WRITEF_WITH(logger, file, level, ...) \
    do \
    { \
        if (logger.should_log(level)) \
        { \
            logger.writef(file, level, { PLUTO_LOGGER_SOURCE_INFO_ARGS }, __VA_ARGS__); \
        } \
    } \
    while(false)

#define PLUTO_LOG_WRITEF(file, level, ...) PLUTO_LOG_WRITEF_WITH(pluto::logger::instance(), file, level, __VA_ARGS__)

#if PLUTO_UTILS_HAS_FORMAT
#define PLUTO_LOG_FORMAT_WITH(logger, file, level, ...) \
    do \
    { \
        if (logger.should_log(level)) \
        { \
            logger.format(file, level, { PLUTO_LOGGER_SOURCE_INFO_ARGS }, __VA_ARGS__); \
        } \
    } \
    while(false)

#define PLUTO_LOG_FORMAT(file, level, ...) PLUTO_LOG_FORMAT_WITH(pluto::logger::instance(), file, level, __VA_ARGS__)
#endif

#define PLUTO_LOG_STREAM_WITH(logger, file, level, ...) \
    do \
    { \
        if (logger.should_log(level)) \
        { \
            (logger.stream(file, level, { PLUTO_LOGGER_SOURCE_INFO_ARGS }) << __VA_ARGS__).end(); \
        } \
    } \
    while (false)

#define PLUTO_LOG_STREAM(file, level, ...) PLUTO_LOG_STREAM_WITH(pluto::logger::instance(), file, level, __VA_ARGS__)

namespace pluto
{
    enum class log_level : signed char
    {
        off         = 9,    // Disable logging.
        fatal       = 8,    // Issues which break the application or a large portion of it.
        critical    = 7,    // Issues which cause high impact or loss of functionality.
        error       = 6,    // Issues which have a noticeable impact but do not affect functionality.
        warning     = 5,    // Issues which should not be noticed or have been mitigated.
        notice      = 4,    // Strange or significant behaviour that is not an issue by itself.
        info        = 3,    // Important updates for tracking application activity.
        debug       = 2,    // Helpful updates for more in-depth tracking.
        trace       = 1,    // Specialised step-by-step tracking updates.
        verbose     = 0,    // Very informative and noisy updates.
        header      = -1,   // Reserved for header info.

        crit = critical,
        warn = warning,
        note = notice,
        verb = verbose,

        ftl = fatal,
        crt = critical,
        err = error,
        wrn = warning,
        ntc = notice,
        inf = info,
        dbg = debug,
        trc = trace,
        vrb = verbose
    };

    struct source_info
    {
        const char* file;
        int         line;
        const char* function;

        PLUTO_UTILS_CONSTEXPR source_info(
            const char* const   file,
            const int           line,
            const char* const   function) :
            file    { file },
            line    { line },
            function{ function } {}

#if PLUTO_UTILS_HAS_SOURCE_LOCATION
        PLUTO_UTILS_CONSTEXPR source_info(const std::source_location& source = std::source_location::current()) :
            file    { source.file_name() },
            line    { static_cast<int>(source.line()) },
            function{ source.function_name() } {}
#endif
    };

    struct log_entry
    {
        typedef PLUTO_LOGGER_CLOCK_TYPE::time_point time_type;

        time_type   time;
        std::size_t thread_id;
        log_level   level;
        source_info source;
        std::string message;

        log_entry(
            const time_type     logTime,
            const std::size_t   threadID,
            const log_level     logLevel,
            const source_info   sourceInfo,
            std::string&&       message) :
            time        { logTime },
            thread_id   { threadID },
            level       { logLevel },
            source      { sourceInfo },
            message     { std::move(message) } {}
    };

    PLUTO_UTILS_NODISCARD_CONSTEXPR const char* log_level_to_lower(const log_level logLevel)
    {
        switch (logLevel)
        {
            case log_level::fatal:      return "fatal";
            case log_level::critical:   return "critical";
            case log_level::error:      return "error";
            case log_level::warning:    return "warning";
            case log_level::notice:     return "notice";
            case log_level::info:       return "info";
            case log_level::debug:      return "debug";
            case log_level::trace:      return "trace";
            case log_level::verbose:    return "verbose";
            case log_level::header:     return "level";
            default:                    return "unknown";
        }
    }

    PLUTO_UTILS_NODISCARD_CONSTEXPR const char* log_level_to_upper(const log_level logLevel)
    {
        switch (logLevel)
        {
            case log_level::fatal:      return "FATAL";
            case log_level::critical:   return "CRITICAL";
            case log_level::error:      return "ERROR";
            case log_level::warning:    return "WARNING";
            case log_level::notice:     return "NOTICE";
            case log_level::info:       return "INFO";
            case log_level::debug:      return "DEBUG";
            case log_level::trace:      return "TRACE";
            case log_level::verbose:    return "VERBOSE";
            case log_level::header:     return "LEVEL";
            default:                    return "UNKNOWN";
        }
    }

    PLUTO_UTILS_NODISCARD_CONSTEXPR const char* log_level_to_title(const log_level logLevel)
    {
        switch (logLevel)
        {
            case log_level::fatal:      return "Fatal";
            case log_level::critical:   return "Critical";
            case log_level::error:      return "Error";
            case log_level::warning:    return "Warning";
            case log_level::notice:     return "Notice";
            case log_level::info:       return "Info";
            case log_level::debug:      return "Debug";
            case log_level::trace:      return "Trace";
            case log_level::verbose:    return "Verbose";
            case log_level::header:     return "Level";
            default:                    return "Unknown";
        }
    }

    PLUTO_UTILS_NODISCARD_CONSTEXPR const char* log_level_to_shortened(const log_level logLevel)
    {
        switch (logLevel)
        {
            case log_level::fatal:      return "FTL";
            case log_level::critical:   return "CRT";
            case log_level::error:      return "ERR";
            case log_level::warning:    return "WRN";
            case log_level::notice:     return "NTC";
            case log_level::info:       return "INF";
            case log_level::debug:      return "DBG";
            case log_level::trace:      return "TRC";
            case log_level::verbose:    return "VRB";
            case log_level::header:     return "LVL";
            default:                    return "UNK";
        }
    }

    PLUTO_UTILS_NODISCARD_CONSTEXPR char log_level_to_char(const log_level logLevel)
    {
        switch (logLevel)
        {
            case log_level::fatal:      return 'F';
            case log_level::critical:   return 'C';
            case log_level::error:      return 'E';
            case log_level::warning:    return 'W';
            case log_level::notice:     return 'N';
            case log_level::info:       return 'I';
            case log_level::debug:      return 'D';
            case log_level::trace:      return 'T';
            case log_level::verbose:    return 'V';
            case log_level::header:     return 'L';
            default:                    return '?';
        }
    }

    class logger
    {
    public:
        typedef PLUTO_LOGGER_CLOCK_TYPE clock_type;

    private:
        class streamer
        {
            logger*             m_logger;
            const std::string   m_logFile;
            const log_level     m_logLevel;
            const source_info   m_sourceInfo;
            std::ostringstream  m_stream;

        public:
            streamer(
                logger*             logger,
                const std::string&  logFile,
                const log_level     logLevel,
                const source_info   sourceInfo) :
                m_logger    { logger },
                m_logFile   { logFile },
                m_logLevel  { logLevel },
                m_sourceInfo{ sourceInfo },
                m_stream    {} {}

            ~streamer()
            {
                end();
            }

            streamer(const streamer&) = delete;

            streamer(streamer&&) = delete;

            streamer& operator=(const streamer&) = delete;

            streamer& operator=(streamer&&) = delete;

            void end()
            {
                if (m_logger && m_logger->should_log(m_logLevel))
                {
                    m_logger->add_log_to_buffer(m_logFile, m_logLevel, m_sourceInfo, std::move(m_stream).str());
                    m_logger = nullptr;
                }
            }

            template<class Value>
            inline streamer& operator<<(const Value& value)
            {
                m_stream << value;
                return *this;
            }
        };

        typedef std::list<log_entry> log_buffer;

        struct log_file
        {
            log_buffer              buffer      {};
            pluto::filesystem::path filePath    {};
            bool                    dirsCreated { false };
        };

        std::atomic_bool        m_isRunning         { true };
        std::atomic<log_level>  m_level             { PLUTO_LOGGER_INITIAL_LEVEL };
        std::atomic_bool        m_createDirs        { PLUTO_LOGGER_INITIAL_CREATE_DIRS };
        std::atomic_bool        m_writeHeader       { PLUTO_LOGGER_INITIAL_WRITE_HEADER };
        std::atomic_size_t      m_fileRotationSize  { PLUTO_LOGGER_INITIAL_FILE_ROTATION_SIZE };
        std::atomic_size_t      m_fileRotationLimit { PLUTO_LOGGER_INITIAL_FILE_ROTATION_LIMIT };
        std::atomic_size_t      m_numDiscardedLogs  { 0 };

        mutable std::mutex              m_bufferMutex       {};
        std::thread                     m_loggingThread     {};
        std::condition_variable         m_loggingCondition  {};
        std::map<std::string, log_file> m_logFiles          {};
        std::size_t                     m_bufferMaxSize     { PLUTO_LOGGER_INITIAL_BUFFER_MAX_SIZE };
        std::size_t                     m_bufferFlushSize   { PLUTO_LOGGER_INITIAL_BUFFER_FLUSH_SIZE };

        mutable std::mutex                                      m_writerMutex   {};
        std::function<void(std::ostream&)>                      m_headerWriter  { PLUTO_LOGGER_INITIAL_HEADER_WRITER };
        std::function<void(std::ostream&, const log_entry&)>    m_logWriter     { PLUTO_LOGGER_INITIAL_LOG_WRITER };

    public:
        logger()
        {
            m_loggingThread = std::thread{ &logger::start_logging, this };
        }

        ~logger()
        {
            {
                const std::unique_lock<std::mutex> lock{ m_bufferMutex };
                m_isRunning.store(false);
            }

            m_loggingCondition.notify_all();

            if (m_loggingThread.joinable())
            {
                m_loggingThread.join();
            }

            // Write all buffers to their files
            for (auto& logFilePair : m_logFiles)
            {
                auto& buffer{ logFilePair.second.buffer };

                if (!buffer.empty())
                {
                    auto& fileName      { logFilePair.first };
                    auto& filePath      { logFilePair.second.filePath };
                    auto& dirsCreated   { logFilePair.second.dirsCreated };

                    write_buffer_to_file(buffer.begin(), buffer.end(), fileName, filePath, dirsCreated);
                }
            }
        }

        logger(const logger&) = delete;

        logger(logger&&) = delete;

        logger& operator=(const logger&) = delete;

        logger& operator=(logger&&) = delete;

        static inline logger& instance()
        {
            static logger instance{};
            return instance;
        }

        static void default_header_writer(std::ostream& stream)
        {
            stream << std::left << std::setfill(' ')
                << std::setw(26) << "Timestamp" << '|'
                << std::right
                << std::setw(7) << "TID" << '|'
                << std::left
                << std::setw(8) << pluto::log_level_to_title(log_level::header) << '|'
#if !PLUTO_LOGGER_HIDE_SOURCE_INFO
                << std::setw(20) << "File Name" << '|'
                << std::right
                << std::setw(5) << "Line" << '|'
                << std::left
                << std::setw(20) << "Function" << '|'
#endif
                << "Message" << '\n'
                << std::setfill('-')
                << std::setw(26) << "" << '+'
                << std::setw(7) << "" << '+'
                << std::setw(8) << "" << '+'
#if !PLUTO_LOGGER_HIDE_SOURCE_INFO
                << std::setw(20) << "" << '+'
                << std::setw(5) << "" << '+'
                << std::setw(20) << "" << '+'
#endif
                << std::setw(7) << ""
                << std::setfill(' ');
        }

        static void default_log_writer(std::ostream& stream, const log_entry& log)
        {
            const auto localTime{ pluto::local_time(pluto::logger::clock_type::to_time_t(log.time)) };

            const auto microseconds{ std::chrono::duration_cast<std::chrono::microseconds>(
                log.time.time_since_epoch()).count() % 1'000'000 };

            stream << std::right << std::setfill('0')
                << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S.")
                << std::setw(6) << microseconds << '|'
                << std::setfill(' ')
                << std::setw(7) << log.thread_id << '|'
                << std::left
                << std::setw(8) << pluto::log_level_to_title(log.level) << '|'
#if !PLUTO_LOGGER_HIDE_SOURCE_INFO
                << std::setw(20) << std::string{ pluto::file_name(log.source.file), 0, 20 } << '|'
                << std::right
                << std::setw(5) << log.source.line << '|'
                << std::left
                << std::setw(20) << std::string{ log.source.function, 0, 20 } << '|'
#endif
                << log.message;
        }

        PLUTO_UTILS_NODISCARD inline bool is_running() const
        {
            return m_isRunning.load();
        }

        PLUTO_UTILS_NODISCARD inline log_level level() const
        {
            return m_level.load();
        }

        PLUTO_UTILS_NODISCARD inline bool create_dirs() const
        {
            return m_createDirs.load();
        }

        PLUTO_UTILS_NODISCARD inline bool write_header() const
        {
            return m_writeHeader.load();
        }

        PLUTO_UTILS_NODISCARD inline std::size_t file_rotation_size() const
        {
            return m_fileRotationSize.load();
        }

        PLUTO_UTILS_NODISCARD inline std::size_t file_rotation_limit() const
        {
            return m_fileRotationLimit.load();
        }

        PLUTO_UTILS_NODISCARD inline std::size_t num_discarded_logs() const
        {
            return m_numDiscardedLogs.load();
        }

        PLUTO_UTILS_NODISCARD inline std::size_t buffer_size(const std::string& logFile) const
        {
            const std::unique_lock<std::mutex> lock{ m_bufferMutex };

            auto it{ m_logFiles.find(logFile) };
            return ((it == m_logFiles.end()) ? 0 : it->second.buffer.size());
        }

        PLUTO_UTILS_NODISCARD inline std::size_t buffer_max_size() const
        {
            const std::unique_lock<std::mutex> lock{ m_bufferMutex };
            return m_bufferMaxSize;
        }

        PLUTO_UTILS_NODISCARD inline std::size_t buffer_flush_size() const
        {
            const std::unique_lock<std::mutex> lock{ m_bufferMutex };
            return m_bufferFlushSize;
        }

        PLUTO_UTILS_NODISCARD inline std::function<void(std::ostream&)> header_writer() const
        {
            const std::unique_lock<std::mutex> lock{ m_writerMutex };
            return m_headerWriter;
        }

        PLUTO_UTILS_NODISCARD inline std::function<void(std::ostream&, const log_entry&)> log_writer() const
        {
            const std::unique_lock<std::mutex> lock{ m_writerMutex };
            return m_logWriter;
        }

        inline logger& level(const log_level level)
        {
            m_level.store(level);
            return *this;
        }

        inline logger& create_dirs(const bool createDirs)
        {
            m_createDirs.store(createDirs);
            return *this;
        }

        inline logger& write_header(const bool writeHeader)
        {
            m_writeHeader.store(writeHeader);
            return *this;
        }

        inline logger& file_rotation_size(const std::size_t fileRotationSize)
        {
            m_fileRotationSize.store(fileRotationSize);
            return *this;
        }

        inline logger& file_rotation_limit(const std::size_t fileRotationLimit)
        {
            m_fileRotationLimit.store(fileRotationLimit);
            return *this;
        }

        inline logger& reset_num_discarded_logs()
        {
            m_numDiscardedLogs.store(0);
            return *this;
        }

        inline logger& buffer_max_size(const std::size_t bufferMaxSize)
        {
            std::unique_lock<std::mutex> lock{ m_bufferMutex };
            auto oldBufferMaxSize{ m_bufferMaxSize };
            m_bufferMaxSize = bufferMaxSize;

            if (m_bufferMaxSize != 0 && m_bufferMaxSize < m_bufferFlushSize && m_bufferMaxSize < oldBufferMaxSize)
            {
                lock.unlock();
                m_loggingCondition.notify_one(); // Wake the logging thread
            }

            return *this;
        }

        inline logger& buffer_flush_size(const std::size_t bufferFlushSize)
        {
            std::unique_lock<std::mutex> lock{ m_bufferMutex };
            auto oldBufferFlushSize{ m_bufferFlushSize };
            m_bufferFlushSize = bufferFlushSize;

            if (m_bufferFlushSize < oldBufferFlushSize)
            {
                lock.unlock();
                m_loggingCondition.notify_one(); // Wake the logging thread
            }

            return *this;
        }

        inline logger& header_writer(std::function<void(std::ostream&)> headerWriter)
        {
            const std::unique_lock<std::mutex> lock{ m_writerMutex };
            m_headerWriter = std::move(headerWriter);
            return *this;
        }

        inline logger& log_writer(std::function<void(std::ostream&, const log_entry&)> logWriter)
        {
            const std::unique_lock<std::mutex> lock{ m_writerMutex };
            m_logWriter = std::move(logWriter);
            return *this;
        }

        PLUTO_UTILS_NODISCARD inline bool should_log(const log_level logLevel) const
        {
            return (is_running() && level() <= logLevel);
        }

        void write(
            const std::string&  logFile,
            const log_level     logLevel,
            const source_info   sourceInfo,
            std::string         message)
        {
            if (should_log(logLevel))
            {
                add_log_to_buffer(logFile, logLevel, sourceInfo, std::move(message));
            }
        }

#if PLUTO_LOGGER_HIDE_SOURCE_INFO
        inline void write(
            const std::string&  logFile,
            const log_level     logLevel,
            std::string         message)
        {
            write(logFile, logLevel, { "", 0, "" }, std::move(message));
        }
#endif

        void writef(
            const std::string&  logFile,
            const log_level     logLevel,
            const source_info   sourceInfo,
            const char* const   scheme,
            ...)
        {
            if (should_log(logLevel))
            {
                std::string message{};
                bool messageCreated{ false };
                std::va_list args, argsCopy;

                va_start(args, scheme);
                va_copy(argsCopy, args);

                try
                {
                    // Create message from scheme and args
                    auto messageLength{ std::vsnprintf(nullptr, 0, scheme, args) };
                    if (0 <= messageLength)
                    {
                        message.resize(messageLength + 1);
                        if (std::vsnprintf(&message[0], message.size(), scheme, argsCopy) == messageLength)
                        {
                            message.resize(messageLength);
                            messageCreated = true;
                        }
                    }
                }
                catch (...) {}

                va_end(args);
                va_end(argsCopy);

                // If message creation failed, use scheme
                if (!messageCreated)
                {
                    message.assign(scheme);
                }

                add_log_to_buffer(logFile, logLevel, sourceInfo, std::move(message));
            }
        }

#if PLUTO_LOGGER_HIDE_SOURCE_INFO
        template<class... Args>
        inline void writef(
            const std::string&  logFile,
            const log_level     logLevel,
            const char* const   scheme,
            Args&&...           args)
        {
            writef(logFile, logLevel, { "", 0, "" }, scheme, std::forward<Args>(args)...);
        }
#endif

#if PLUTO_UTILS_HAS_FORMAT
        template<class... Args>
        void format(
            const std::string&                  logFile,
            const log_level                     logLevel,
            const source_info                   sourceInfo,
            const std::format_string<Args...>   scheme,
            Args&&...                           args)
        {
            if (should_log(logLevel))
            {
                add_log_to_buffer(
                    logFile,
                    logLevel,
                    sourceInfo,
                    std::vformat(scheme.get(), std::make_format_args(args...)));
            }
        }

#if PLUTO_LOGGER_HIDE_SOURCE_INFO
        template<class... Args>
        inline void format(
            const std::string&                  logFile,
            const log_level                     logLevel,
            const std::format_string<Args...>   scheme,
            Args&&...                           args)
        {
            format(logFile, logLevel, { "", 0, "" }, scheme, std::forward<Args>(args)...);
        }
#endif
#endif

        PLUTO_UTILS_NODISCARD inline streamer stream(
            const std::string&  logFile,
            const log_level     logLevel,
#if PLUTO_LOGGER_HIDE_SOURCE_INFO
            const source_info   sourceInfo = { "", 0, "" })
#else
            const source_info   sourceInfo)
#endif
        {
            return { this, logFile, logLevel, sourceInfo };
        }

    private:
        void add_log_to_buffer(
            const std::string&  logFile,
            const log_level     logLevel,
            const source_info   sourceInfo,
            std::string&&       message)
        {
            const auto logTime  { clock_type::now() };
            const auto threadID { pluto::thread_id() };

            std::unique_lock<std::mutex> lock{ m_bufferMutex };

            auto it{ m_logFiles.find(logFile) };
            if (it == m_logFiles.end())
            {
                it = m_logFiles.emplace(logFile, log_file{}).first;
            }

            auto& buffer{ it->second.buffer };

            if (m_bufferMaxSize == 0 || buffer.size() < m_bufferMaxSize)
            {
                buffer.emplace_front(logTime, threadID, logLevel, sourceInfo, std::move(message));

                if (m_bufferFlushSize <= buffer.size() || buffer.size() == m_bufferMaxSize)
                {
                    lock.unlock();
                    m_loggingCondition.notify_one(); // Wake the logging thread
                }
            }
            else
            {
                // Buffer is full, discard log
                ++m_numDiscardedLogs;
            }
        }

        static std::ofstream open_file_stream(const pluto::filesystem::path& filePath)
        {
            std::ofstream fileStream{ filePath, (std::ios_base::ate | std::ios_base::app) };

            if (!fileStream.is_open() || !fileStream.good())
            {
                throw pluto::filesystem::filesystem_error{
                    "pluto::logger failed to open file", filePath, std::make_error_code(std::errc::io_error) };
            }

            return fileStream;
        }

        void rotate_file(const pluto::filesystem::path& filePath) const
        {
            const auto stem             { filePath.stem().string() };
            const auto extension        { filePath.extension().string() };
            const auto parentPath       { filePath.parent_path() };
            const auto fileRotationLimit{ file_rotation_limit() };

            std::size_t numFiles{ 0 };
            for (std::size_t i{ 0 }; ; ++i)
            {
                const auto thisStem{ stem + ((i == 0) ? "" : ("_" + std::to_string(i))) };
                const auto thisPath{ parentPath / (thisStem + extension) };

                if (!pluto::filesystem::exists(thisPath))
                {
                    break;
                }

                if (i < fileRotationLimit)
                {
                    ++numFiles;
                    continue;
                }

                pluto::filesystem::remove(thisPath);
            }

            for (auto i{ numFiles }; 0 < i;)
            {
                const auto newStem{ stem + "_" + std::to_string(i) };
                const auto newPath{ parentPath / (newStem + extension) };

                --i;

                const auto oldStem{ stem + ((i == 0) ? "" : ("_" + std::to_string(i))) };
                const auto oldPath{ parentPath / (oldStem + extension) };

                pluto::filesystem::rename(oldPath, newPath);
            }
        }

        log_buffer::iterator write_buffer_to_file(
            const log_buffer::iterator  begin,
            const log_buffer::iterator  end,
            const std::string&          fileName,
            pluto::filesystem::path&    filePath,
            bool&                       dirsCreated) const
        {
            auto itWritten{ end };

            try
            {
                // Get file path if empty
                if (filePath.empty())
                {
                    filePath = pluto::filesystem::absolute(fileName);
                }

                // Create path to file if needed
                if (create_dirs() && !dirsCreated)
                {
                    pluto::filesystem::create_directories(filePath.parent_path());
                    dirsCreated = true;
                }

                const auto writeHeader      { write_header() };
                const auto fileRotationSize { file_rotation_size() };

                std::unique_lock<std::mutex> lock{ m_writerMutex };
                const auto headerWriter { m_headerWriter ? m_headerWriter : default_header_writer };
                const auto logWriter    { m_logWriter ? m_logWriter : default_log_writer };
                lock.unlock();

                auto fileStream         { open_file_stream(filePath) };
                bool shouldWriteHeader  { writeHeader && fileStream.tellp() == 0 };

                while (itWritten != begin)
                {
                    // Rotate file if needed
                    if (fileRotationSize != 0 && fileRotationSize <= static_cast<std::size_t>(fileStream.tellp()))
                    {
                        fileStream.close();
                        rotate_file(filePath);
                        fileStream = open_file_stream(filePath);
                        shouldWriteHeader = (writeHeader && fileStream.tellp() == 0);
                    }

                    // Write header if needed
                    if (shouldWriteHeader)
                    {
                        shouldWriteHeader = false;
                        headerWriter(fileStream);
                        fileStream << '\n';
                    }

                    --itWritten;
                    logWriter(fileStream, *itWritten);
                    fileStream << '\n';
                }
            }
            catch (const pluto::filesystem::filesystem_error&) {}

            return itWritten;
        }

        void start_logging()
        {
            bool shouldWait{ false };
            std::unique_lock<std::mutex> lock{ m_bufferMutex };

            while (m_isRunning.load())
            {
                if (shouldWait)
                {
                    m_loggingCondition.wait(lock);
                    shouldWait = false;
                }
                else
                {
                    shouldWait = true;

                    for (auto& logFilePair : m_logFiles)
                    {
                        auto& buffer{ logFilePair.second.buffer };

                        if (!buffer.empty() && (m_bufferFlushSize <= buffer.size() ||
                            (m_bufferMaxSize != 0 && m_bufferMaxSize <= buffer.size())))
                        {
                            auto& fileName      { logFilePair.first };
                            auto& filePath      { logFilePair.second.filePath };
                            auto& dirsCreated   { logFilePair.second.dirsCreated };

                            const auto begin{ buffer.begin() };
                            const auto end  { buffer.end() };

                            // Doesn't require synchronization.
                            // Since this thread stays within the range gotten when locked
                            // and other threads only add before begin, unlocking is fine.
                            //
                            // Note:
                            // Other threads add to the front of the log buffer and this
                            // thread reads logs from back to front. This is done because
                            // when you add logs to the back, the end node is pushed out,
                            // which means you can't take an end iterator and unlock.
                            // This way is cleaner.
                            lock.unlock();

                            // Since other threads can add logs, don't wait when done.
                            shouldWait = false;

                            const auto itWritten{ write_buffer_to_file(begin, end, fileName, filePath, dirsCreated) };

                            lock.lock();

                            // Erase the logs after re-locking.
                            buffer.erase(itWritten, end);
                        }
                    }
                }
            }
        }
    };
}

#endif
