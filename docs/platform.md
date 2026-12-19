# Pluto Utils
[Back to README](../README.md#documentation)

## platform.hpp

### file_name()
Takes a **const char\*** for the file path. Gets the file name by finding the last occurrence of **'\\'** or **'/'**. Returns a **const char\*** for the file name.

### process_id()
Returns an **int** for the current process id.

### thread_id()
Returns a **std::size_t** for the current thread id.

### local_time()
Takes a **std::time_t** for the POSIX time. Returns a **std::tm** for that time in local time using **localtime_s()** or **localtime_r()**.

### gm_time()
Takes a **std::time_t** for the POSIX time. Returns a **std::tm** for that time in Greenwich Mean Time using **gmtime_s()** or **gmtime_r()**.
