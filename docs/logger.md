# Pluto Utils
[Back to README](../README.md#documentation)

## logger.hpp
This logger is thread-safe.

This logger can be configured with macros, or with setters.

I would recommend using the logging macros, rather than calling the logging functions. The macros are optimised to check the logger level before calling the logging function. If extra work is required to create the message, it can be avoided if the message isn't logged.

I would also recommend having your own header file that includes this logger, configures it and defines its own macros for logging that forward to [PLUTO_LOG_WRITE](#PLUTO_LOG_WRITE), [PLUTO_LOG_WRITEF](#PLUTO_LOG_WRITEF), [PLUTO_LOG_FORMAT](#PLUTO_LOG_FORMAT) or [PLUTO_LOG_STREAM](#PLUTO_LOG_STREAM).

The default behaviour is to write log details in a column format. These columns include timestamp, thread id, level, file name, line, function and message.

Have a look at some of the examples for suggestions on how to set up and use this logger.

Sample output:
```
Timestamp                 |    TID|Level   |File Name           | Line|Function            |Message
--------------------------+-------+--------+--------------------+-----+--------------------+-------
2026-08-08 13:41:40.380332|  45336|Fatal   |log_default.cpp     |   27|main                |Log writef 0 of 100
2026-08-08 13:41:40.380372|  45336|Critical|log_default.cpp     |   28|main                |Log writef 0 of 100
2026-08-08 13:41:40.380383|  45336|Error   |log_default.cpp     |   29|main                |Log writef 0 of 100
2026-08-08 13:41:40.380386|  45336|Warning |log_default.cpp     |   30|main                |Log writef 0 of 100
2026-08-08 13:41:40.380388|  45336|Notice  |log_default.cpp     |   31|main                |Log writef 0 of 100
2026-08-08 13:41:40.380393|  45336|Info    |log_default.cpp     |   32|main                |Log writef 0 of 100
2026-08-08 13:41:40.380396|  45336|Debug   |log_default.cpp     |   33|main                |Log writef 0 of 100
2026-08-08 13:41:40.380398|  45336|Trace   |log_default.cpp     |   34|main                |Log writef 0 of 100
2026-08-08 13:41:40.380401|  45336|Verbose |log_default.cpp     |   35|main                |Log writef 0 of 100
```

### PLUTO_LOGGER_CLOCK_TYPE
Define this macro to be a clock from **std::chrono**. Sets the clock type. See [clock_type](#clock_type). Defaults to **std::chrono::system_clock**.

### PLUTO_LOGGER_HIDE_SOURCE_INFO
Define this macro as 1 to hide all source info. This will prevent the logger from using macros that expose the file name, line number and function name. Defaults to 0.

### PLUTO_LOGGER_SOURCE_INFO_ARGS
Define this macro to be the arguments that are passed to [pluto::source_info](#source_info) in logging macros. Defaults to **\_\_FILE\_\_, \_\_LINE\_\_, \_\_func\_\_** when [PLUTO_LOGGER_HIDE_SOURCE_INFO](#PLUTO_LOGGER_HIDE_SOURCE_INFO) is 0, and **"", 0, ""** when 1.

### PLUTO_LOGGER_INITIAL_LEVEL
Define this macro as a [pluto::log_level](#log_level). Sets the initial logger level. See [level()](#level). Defaults to **pluto::log_level::verbose**.

### PLUTO_LOGGER_INITIAL_CREATE_DIRS
Define this macro as **false** to initially disable directory creation for log files. See [create_dirs()](#create_dirs). Defaults to **true**.

### PLUTO_LOGGER_INITIAL_WRITE_HEADER
Define this macro as **false** to initially disable writing of the header for log files. See [write_header()](#write_header). Defaults to **true**.

### PLUTO_LOGGER_INITIAL_FILE_ROTATION_SIZE
Define this macro to be a **std::size_t**. Sets the initial log file rotation size. See [file_rotation_size()](#file_rotation_size). Defaults to 0, which means no rotation (in bytes).

### PLUTO_LOGGER_INITIAL_FILE_ROTATION_LIMIT
Define this macro to be a **std::size_t**. Sets the initial log file rotation limit. See [file_rotation_limit()](#file_rotation_limit). Defaults to 1.

### PLUTO_LOGGER_INITIAL_BUFFER_MAX_SIZE
Define this macro to be a **std::size_t**. Sets the initial log buffer max size. See [buffer_max_size()](#buffer_max_size). Defaults to 0, which means unlimited.

### PLUTO_LOGGER_INITIAL_BUFFER_FLUSH_SIZE
Define this macro to be a **std::size_t**. Sets the initial log buffer flush size. See [buffer_flush_size()](#buffer_flush_size). Defaults to 1.

### PLUTO_LOGGER_INITIAL_HEADER_WRITER
Define this macro to be a **std::function\<void(std::ostream&)\>**. Sets the initial header writer. See [header_writer()](#header_writer). Defaults to **nullptr**, which means [pluto::logger::default_header_writer()](#default_header_writer).

### PLUTO_LOGGER_INITIAL_LOG_WRITER
Define this macro to be a **std::function\<void(std::ostream&, const log_entry&)\>**. Sets the initial log writer. See [log_writer()](#log_writer). Defaults to **nullptr**, which means [pluto::logger::default_log_writer()](#default_log_writer).

### PLUTO_LOG_WRITE_WITH
Definition that takes a logger, a file, a level and any number of additional arguments and passes them to [write()](#write) on the logger.

### PLUTO_LOG_WRITE
Definition that takes a file, a level and any number of additional arguments and passes them to [write()](#write) on the logger instance.

### PLUTO_LOG_WRITEF_WITH
Definition that takes a logger, a file, a level and any number of additional arguments and passes them to [writef()](#writef) on the logger.

### PLUTO_LOG_WRITEF
Definition that takes a file, a level and any number of additional arguments and passes them to [writef()](#writef) on the logger instance.

### PLUTO_LOG_FORMAT_WITH
Definition that takes a logger, a file, a level and any number of additional arguments and passes them to [format()](#format) on the logger.

### PLUTO_LOG_FORMAT
Definition that takes a file, a level and any number of additional arguments and passes them to [format()](#format) on the logger instance.

### PLUTO_LOG_STREAM_WITH
Definition that takes a logger, a file, a level and any number of additional arguments and passes them to [stream()](#stream) on the logger. The additional arguments are streamed to the streamer.

### PLUTO_LOG_STREAM
Definition that takes a file, a level and any number of additional arguments and passes them to [stream()](#stream) on the logger instance. The additional arguments are streamed to the streamer.

### log_level
Represents a log level. Level options are:
- **off**: Disable logging.
- **fatal**/**ftl**: Issues which break the application or a large portion of it.
- **critical**/**crit**/**crt**: Issues which cause high impact or loss of functionality.
- **error**/**err**: Issues which have a noticeable impact but do not affect functionality.
- **warning**/**warn**/**wrn**: Issues which should not be noticed or have been mitigated.
- **notice**/**note**/**ntc**: Strange or significant behaviour that is not an issue by itself.
- **info**/**inf**: Important updates for tracking application activity.
- **debug**/**dbg**: Helpful updates for more in-depth tracking.
- **trace**/**trc**: Specialised step-by-step tracking updates.
- **verbose**/**verb**/**vrb**: Very informative and noisy updates.
- **header**: Not an actual level. Used to get the level header.

### source_info
Represents information about some source code.
- Can be constructed with no arguments, but this requires C++ 20 or above, and **std::source_location**.

#### file
A **const char\*** representing the source file.

#### line
An **int** representing the source line number.

#### function
A **const char\*** representing the source function.

### log_entry
Represents information about a single log.

#### time_type
The type of the time point used for [time](#time). Defaults to [PLUTO_LOGGER_CLOCK_TYPE](#PLUTO_LOGGER_CLOCK_TYPE)**::time_point**.

#### time
A [pluto::log_entry::time_type](#time_type) representing the time the log entry was created. This time is recorded by the calling thread, not the logging thread.

#### thread_id
A **std::size_t** representing the thread id of the calling thread, not the logging thread.

#### level
A [pluto::log_level](#log_level) representing the level of the log entry.

#### source
A [pluto::source_info](#source_info) representing the source code details for the calling thread before it entered the logger.

#### message
A **std::string** representing the log message.

### log_level_to_lower()
Takes a [pluto::log_level](#log_level). Returns a lowercased **const char\*** corresponding to that log level.

### log_level_to_upper()
Takes a [pluto::log_level](#log_level). Returns an uppercased **const char\*** corresponding to that log level.

### log_level_to_title()
Takes a [pluto::log_level](#log_level). Returns a titled **const char\*** corresponding to that log level.

### log_level_to_shortened()
Takes a [pluto::log_level](#log_level). Returns a three-character uppercased **const char\*** corresponding to that log level.

### log_level_to_char()
Takes a [pluto::log_level](#log_level). Returns an uppercased **char** corresponding to that log level.

### logger
Constructor takes no arguments.

#### clock_type
The type of the clock. Defaults to [PLUTO_LOGGER_CLOCK_TYPE](#PLUTO_LOGGER_CLOCK_TYPE).

#### instance()
Returns a reference to a local static **pluto::logger** instance.

#### default_header_writer()
Takes a **std::ostream**. Writes the default header which labels the columns for log details.

#### default_log_writer()
Takes a **std::ostream** and a [pluto::log_entry](#log_entry). Writes the default log details in a column format.

#### is_running()
Returns a **bool** representing whether the logging thread is currently running.

#### level()
1. Returns a [pluto::log_level](#log_level) representing the current log level.
2. Takes a [pluto::log_level](#log_level) and sets this to be the new log level.

#### create_dirs()
1. Returns a **bool** representing whether the logger is set to create the directory chain for a log file if it doesn't exist.
2. Takes a **bool** and sets the logger to either create the directory chain for a log file if it doesn't exist or not.

#### write_header()
1. Returns a **bool** representing whether the logger is set to write a header at the start of every log file.
2. Takes a **bool** and sets the logger to either write a header at the start of every log file or not.

#### file_rotation_size()
The size of the file (in bytes) whereby, after this size is hit, the file will be rotated. Rotated means that the current file will have "_1" appended, and any other files will have their index incremented. 0 means no rotation, and log files will grow indefinitely.
1. Returns a **std::size_t** representing the current log file rotation size.
2. Takes a **std::size_t** and sets this to be the new log file rotation size.

#### file_rotation_limit()
The limit to the number of older files that are stored. If that number is 5, then you'd get "log", "log_1", "log_2", "log_3", "log_4" and "log_5" with the latest logs. See [file_rotation_size()](#file_rotation_size) for disabling rotation.
1. Returns a **std::size_t** representing the current log file rotation limit.
2. Takes a **std::size_t** and sets this to be the new log file rotation limit.

#### num_discarded_logs()
Returns a **std::size_t** representing the current number of discarded logs.
- Logs will be discarded when the buffer is full and a new log cannot be added.
- If this is a problem, then you can increase the size of the log buffer with [buffer_max_size()](#buffer_max_size), or reduce the frequency of logging.
- If you're logging to multiple files, you can use multiple loggers, which means multiple logging threads.

#### reset_num_discarded_logs()
Resets the number of discarded logs back to 0. See [num_discarded_logs()](#num_discarded_logs).

#### buffer_size()
Takes a **std::string** for the log file. Returns a **std::size_t** representing the current log buffer size.

#### buffer_max_size()
The max number of logs to store and feed to the logging thread. Lowering the log buffer max size will not shrink the log buffer, as this could interfere with the logging thread. Instead, new logs will be discarded until there is room for them. 0 means no limit.
1. Returns a **std::size_t** representing the current log buffer max size.
2. Takes a **std::size_t** and sets this to be the new log buffer max size.

#### buffer_flush_size()
The number of logs to store before waking the logging thread. 0 or 1 will wake the logging thread after each log is added to the buffer. The logging thread is also woken when the buffer is full.
1. Returns a **std::size_t** representing the current log buffer flush size.
2. Takes a **std::size_t** and sets this to be the new log buffer flush size.

#### header_writer()
The function that writes the start of every log file when enabled. **nullptr** means [pluto::logger::default_header_writer()](#default_header_writer).
1. Returns a **std::function\<void(std::ostream&)\>** representing the current header writer.
2. Takes a **std::function\<void(std::ostream&)\>** and sets this to be the new header writer.

#### log_writer()
The function that writes the desired details for every log entry. **nullptr** means [pluto::logger::default_log_writer()](#default_log_writer).
1. Returns a **std::function\<void(std::ostream&, const log_entry&)\>** representing the current log writer.
2. Takes a **std::function\<void(std::ostream&, const log_entry&)\>** and sets this to be the new log writer.

#### should_log()
Takes a [pluto::log_level](#log_level). Returns a **bool** representing whether logging is enabled and the level is an equal or higher priority than the logger level.

#### write()
Takes a **std::string** for the log file, a [pluto::log_level](#log_level) for the log level, a [pluto::source_info](#source_info) for the source info and a **std::string** for the message.
- Adds the log message to the corresponding log file buffer, if the level should be logged.
- If [PLUTO_LOGGER_HIDE_SOURCE_INFO](#PLUTO_LOGGER_HIDE_SOURCE_INFO) is 1, then source info can be omitted.

#### writef()
Takes a **std::string** for the log file, a [pluto::log_level](#log_level) for the log level, a [pluto::source_info](#source_info) for the source info, a **const char\*** for the scheme and any number of additional arguments. Message creation is done by **std::vsnprintf()**.
- Adds the created log message to the corresponding log file buffer, if the level should be logged.
- If [PLUTO_LOGGER_HIDE_SOURCE_INFO](#PLUTO_LOGGER_HIDE_SOURCE_INFO) is 1, then source info can be omitted.

#### format()
Takes a **std::string** for the log file, a [pluto::log_level](#log_level) for the log level, a [pluto::source_info](#source_info) for the source info, a **std::format_string\<\>** for the scheme and any number of additional arguments. Message creation is done by **std::vformat()**.
- Requires C++ 20 or above, and **std::format**.
- Adds the created log message to the corresponding log file buffer, if the level should be logged.
- If [PLUTO_LOGGER_HIDE_SOURCE_INFO](#PLUTO_LOGGER_HIDE_SOURCE_INFO) is 1, then source info can be omitted.

#### stream()
Takes a **std::string** for the log file, a [pluto::log_level](#log_level) for the log level and a [pluto::source_info](#source_info) for the source info. Returns a **pluto::logger::streamer** that can be streamed to.
- The log info is created and added to the log buffer when either **end()** is called or the streamer is destroyed. If you stream to the returned streamer but don't capture it, it'll be destroyed immediately.
- If [PLUTO_LOGGER_HIDE_SOURCE_INFO](#PLUTO_LOGGER_HIDE_SOURCE_INFO) is 1, then source info can be omitted.
