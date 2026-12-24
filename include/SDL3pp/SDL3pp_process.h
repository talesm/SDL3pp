#ifndef SDL3PP_PROCESS_H_
#define SDL3PP_PROCESS_H_

#include <SDL3/SDL_process.h>
#include "SDL3pp_iostream.h"
#include "SDL3pp_properties.h"
#include "SDL3pp_stdinc.h"

namespace SDL {

/**
 * @defgroup CategoryProcess Process Control
 *
 * Process control support.
 *
 * These functions provide a cross-platform way to spawn and manage OS-level
 * processes.
 *
 * You can create a new subprocess with CreateProcess() and optionally read and
 * write to it using ReadProcess() or GetProcessInput() and GetProcessOutput().
 * If more advanced functionality like chaining input between processes is
 * necessary, you can use CreateProcessWithProperties().
 *
 * You can get the status of a created process with WaitProcess(), or terminate
 * the process with KillProcess().
 *
 * Don't forget to call DestroyProcess() to clean up, whether the process
 * process was killed, terminated on its own, or is still running!
 *
 * @{
 */

// Forward decl
struct ProcessBase;

// Forward decl
struct Process;

/// Alias to raw representation for Process.
using ProcessRaw = SDL_Process*;

/**
 * Reference for Process.
 *
 * This does not take ownership!
 */
using ProcessRef = ResourceRefT<ProcessBase>;

/**
 * Description of where standard I/O should be directed when creating a process.
 *
 * If a standard I/O stream is set to PROCESS_STDIO_INHERITED, it will go to the
 * same place as the application's I/O stream. This is the default for standard
 * output and standard error.
 *
 * If a standard I/O stream is set to SDL_PROCESS_STDIO_nullptr, it is connected
 * to `NUL:` on Windows and `/dev/null` on POSIX systems. This is the default
 * for standard input.
 *
 * If a standard I/O stream is set to PROCESS_STDIO_APP, it is connected to a
 * new IOStream that is available to the application. Standard input will be
 * available as `prop.Process.STDIN_POINTER` and allows GetProcessInput(),
 * standard output will be available as `prop.Process.STDOUT_POINTER` and allows
 * ReadProcess() and GetProcessOutput(), and standard error will be available as
 * `prop.Process.STDERR_POINTER` in the properties for the created process.
 *
 * If a standard I/O stream is set to PROCESS_STDIO_REDIRECT, it is connected to
 * an existing IOStream provided by the application. Standard input is provided
 * using `prop.Process.Create.STDIN_POINTER`, standard output is provided using
 * `prop.Process.Create.STDOUT_POINTER`, and standard error is provided using
 * `prop.Process.Create.STDERR_POINTER` in the creation properties. These
 * existing streams should be closed by the application once the new process is
 * created.
 *
 * In order to use an IOStream with PROCESS_STDIO_REDIRECT, it must have
 * `prop.IOStream.WINDOWS_HANDLE_POINTER` or
 * `prop.IOStream.FILE_DESCRIPTOR_NUMBER` set. This is true for streams
 * representing files and process I/O.
 *
 * @since This enum is available since SDL 3.2.0.
 *
 * @sa CreateProcessWithProperties
 * @sa GetProcessProperties
 * @sa ReadProcess
 * @sa GetProcessInput
 * @sa GetProcessOutput
 */
using ProcessIO = SDL_ProcessIO;

constexpr ProcessIO PROCESS_STDIO_INHERITED =
  SDL_PROCESS_STDIO_INHERITED; ///< The I/O stream is inherited from the
                               ///< application.

constexpr ProcessIO PROCESS_STDIO_NULL =
  SDL_PROCESS_STDIO_NULL; ///< The I/O stream is ignored.

/**
 * The I/O stream is connected to a new IOStream that the application can read
 * or write
 */
constexpr ProcessIO PROCESS_STDIO_APP = SDL_PROCESS_STDIO_APP;

/// The I/O stream is redirected to an existing IOStream.
constexpr ProcessIO PROCESS_STDIO_REDIRECT = SDL_PROCESS_STDIO_REDIRECT;

/**
 * Base class to Process.
 *
 * @see Process
 */
struct ProcessBase : ResourceBaseT<ProcessRaw>
{
  using ResourceBaseT::ResourceBaseT;

  /**
   * Destroy a previously created process object.
   *
   * Note that this does not stop the process, just destroys the SDL object used
   * to track it. If you want to stop the process you should use KillProcess().
   *
   * @threadsafety This function is not thread safe.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateProcess
   * @sa CreateProcessWithProperties
   * @sa KillProcess
   */
  void Destroy();

  /**
   * Get the properties associated with a process.
   *
   * The following read-only properties are provided by SDL:
   *
   * - `prop.Process.PID_NUMBER`: the process ID of the process.
   * - `prop.Process.STDIN_POINTER`: an IOStream that can be used to write input
   *   to the process, if it was created with `prop.Process.Create.STDIN_NUMBER`
   *   set to `PROCESS_STDIO_APP`.
   * - `prop.Process.STDOUT_POINTER`: a non-blocking IOStream that can be used
   *   to read output from the process, if it was created with
   *   `prop.Process.Create.STDOUT_NUMBER` set to `PROCESS_STDIO_APP`.
   * - `prop.Process.STDERR_POINTER`: a non-blocking IOStream that can be used
   *   to read error output from the process, if it was created with
   *   `prop.Process.Create.STDERR_NUMBER` set to `PROCESS_STDIO_APP`.
   * - `prop.Process.BACKGROUND_BOOLEAN`: true if the process is running in the
   *   background.
   *
   * @returns a valid property ID on success.
   * @throws Error on failure.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateProcess
   * @sa CreateProcessWithProperties
   */
  PropertiesRef GetProperties() const;

  /**
   * Read all the output from a process.
   *
   * If a process was created with I/O enabled, you can use this function to
   * read the output. This function blocks until the process is complete,
   * capturing all output, and providing the process exit code.
   *
   * The data is allocated with a zero byte at the end (null terminated) for
   * convenience. This extra byte is not included in the value reported via
   * `datasize`.
   *
   * The data should be freed with free().
   *
   * @param exitcode a pointer filled in with the process exit code if the
   *                 process has exited, may be nullptr.
   * @returns the data or nullptr on failure; call GetError() for more
   *          information.
   *
   * @threadsafety This function is not thread safe.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateProcess
   * @sa CreateProcessWithProperties
   * @sa DestroyProcess
   */
  StringResult Read(int* exitcode = nullptr);

  /**
   * Read all the output from a process.
   *
   * If a process was created with I/O enabled, you can use this function to
   * read the output. This function blocks until the process is complete,
   * capturing all output, and providing the process exit code.
   *
   * The data is allocated with a zero byte at the end (null terminated) for
   * convenience. This extra byte is not included in the value reported via
   * `datasize`.
   *
   * The data should be freed with free().
   *
   * @param exitcode a pointer filled in with the process exit code if the
   *                 process has exited, may be nullptr.
   * @returns the data or nullptr on failure; call GetError() for more
   *          information.
   *
   * @threadsafety This function is not thread safe.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa ProcessRef.Create
   */
  template<class T>
  OwnArray<T> ReadAs(int* exitcode = nullptr)
  {
    StringResult data = Read(exitcode);
    if (data.empty()) return {};
    size_t sz = data.size() / sizeof(T);
    return OwnArray{static_cast<T*>(data.release()), sz};
  }

  /**
   * Get the IOStream associated with process standard input.
   *
   * The process must have been created with CreateProcess() and pipe_stdio set
   * to true, or with CreateProcessWithProperties() and
   * `prop.Process.Create.STDIN_NUMBER` set to `PROCESS_STDIO_APP`.
   *
   * Writing to this stream can return less data than expected if the process
   * hasn't read its input. It may be blocked waiting for its output to be read,
   * if so you may need to call GetProcessOutput() and read the output in
   * parallel with writing input.
   *
   * @returns the input stream or nullptr on failure; call GetError() for more
   *          information.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateProcess
   * @sa CreateProcessWithProperties
   * @sa GetProcessOutput
   */
  IOStreamRef GetInput();

  /**
   * Get the IOStream associated with process standard output.
   *
   * The process must have been created with CreateProcess() and pipe_stdio set
   * to true, or with CreateProcessWithProperties() and
   * `prop.Process.Create.STDOUT_NUMBER` set to `PROCESS_STDIO_APP`.
   *
   * Reading from this stream can return 0 with GetIOStatus() returning
   * IO_STATUS_NOT_READY if no output is available yet.
   *
   * @returns the output stream or nullptr on failure; call GetError() for more
   *          information.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateProcess
   * @sa CreateProcessWithProperties
   * @sa GetProcessInput
   */
  IOStreamRef GetOutput();

  /**
   * Stop a process.
   *
   * @param force true to terminate the process immediately, false to try to
   *              stop the process gracefully. In general you should try to stop
   *              the process gracefully first as terminating a process may
   *              leave it with half-written data or in some other unstable
   *              state.
   * @throws Error on failure.
   *
   * @threadsafety This function is not thread safe.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateProcess
   * @sa CreateProcessWithProperties
   * @sa WaitProcess
   * @sa DestroyProcess
   */
  void Kill(bool force);

  /**
   * Wait for a process to finish.
   *
   * This can be called multiple times to get the status of a process.
   *
   * The exit code will be the exit code of the process if it terminates
   * normally, a negative signal if it terminated due to a signal, or -255
   * otherwise. It will not be changed if the process is still running.
   *
   * If you create a process with standard output piped to the application
   * (`pipe_stdio` being true) then you should read all of the process output
   * before calling WaitProcess(). If you don't do this the process might be
   * blocked indefinitely waiting for output to be read and WaitProcess() will
   * never return true;
   *
   * @param block If true, block until the process finishes; otherwise, report
   *              on the process' status.
   * @param exitcode a pointer filled in with the process exit code if the
   *                 process has exited, may be nullptr.
   * @returns true if the process exited, false otherwise.
   *
   * @threadsafety This function is not thread safe.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateProcess
   * @sa CreateProcessWithProperties
   * @sa KillProcess
   * @sa DestroyProcess
   */
  bool Wait(bool block, int* exitcode);
};

/**
 * An opaque handle representing a system process.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa CreateProcess
 *
 * @cat resource
 */
struct Process : ProcessBase
{
  using ProcessBase::ProcessBase;

  /**
   * Constructs from raw Process.
   *
   * @param resource a ProcessRaw to be wrapped.
   *
   * This assumes the ownership, call release() if you need to take back.
   */
  constexpr explicit Process(ProcessRaw resource) noexcept
    : ProcessBase(resource)
  {
  }

  /// Move constructor
  constexpr Process(Process&& other) noexcept
    : Process(other.release())
  {
  }

  /**
   * Create a new process.
   *
   * The path to the executable is supplied in args[0]. args[1..N] are
   * additional arguments passed on the command line of the new process, and the
   * argument list should be terminated with a nullptr, e.g.:
   *
   * ```c
   * const char *args[] = { "myprogram", "argument", nullptr };
   * ```
   *
   * Setting pipe_stdio to true is equivalent to setting
   * `prop.Process.Create.STDIN_NUMBER` and `prop.Process.Create.STDOUT_NUMBER`
   * to `PROCESS_STDIO_APP`, and will allow the use of ReadProcess() or
   * GetProcessInput() and GetProcessOutput().
   *
   * See CreateProcessWithProperties() for more details.
   *
   * @param args the path and arguments for the new process.
   * @param pipe_stdio true to create pipes to the process's standard input and
   *                   from the process's standard output, false for the process
   *                   to have no input and inherit the application's standard
   *                   output.
   * @post the newly created and running process, or nullptr if the process
   *       couldn't be created.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateProcessWithProperties
   * @sa GetProcessProperties
   * @sa ReadProcess
   * @sa GetProcessInput
   * @sa GetProcessOutput
   * @sa KillProcess
   * @sa WaitProcess
   * @sa DestroyProcess
   */
  Process(const char* const* args, bool pipe_stdio);

  /**
   * Create a new process with the specified properties.
   *
   * These are the supported properties:
   *
   * - `prop.Process.Create.ARGS_POINTER`: an array of strings containing the
   *   program to run, any arguments, and a nullptr pointer, e.g. const char
   *   *args[] = { "myprogram", "argument", nullptr }. This is a required
   *   property.
   * - `prop.Process.Create.ENVIRONMENT_POINTER`: an Environment pointer. If
   *   this property is set, it will be the entire environment for the process,
   *   otherwise the current environment is used.
   * - `prop.Process.Create.WORKING_DIRECTORY_STRING`: a UTF-8 encoded string
   *   representing the working directory for the process, defaults to the
   *   current working directory.
   * - `prop.Process.Create.STDIN_NUMBER`: an ProcessIO value describing where
   *   standard input for the process comes from, defaults to
   *   `SDL_PROCESS_STDIO_nullptr`.
   * - `prop.Process.Create.STDIN_POINTER`: an IOStream pointer used for
   *   standard input when `prop.Process.Create.STDIN_NUMBER` is set to
   *   `PROCESS_STDIO_REDIRECT`.
   * - `prop.Process.Create.STDOUT_NUMBER`: an ProcessIO value describing where
   *   standard output for the process goes to, defaults to
   *   `PROCESS_STDIO_INHERITED`.
   * - `prop.Process.Create.STDOUT_POINTER`: an IOStream pointer used for
   *   standard output when `prop.Process.Create.STDOUT_NUMBER` is set to
   *   `PROCESS_STDIO_REDIRECT`.
   * - `prop.Process.Create.STDERR_NUMBER`: an ProcessIO value describing where
   *   standard error for the process goes to, defaults to
   *   `PROCESS_STDIO_INHERITED`.
   * - `prop.Process.Create.STDERR_POINTER`: an IOStream pointer used for
   *   standard error when `prop.Process.Create.STDERR_NUMBER` is set to
   *   `PROCESS_STDIO_REDIRECT`.
   * - `prop.Process.Create.STDERR_TO_STDOUT_BOOLEAN`: true if the error output
   *   of the process should be redirected into the standard output of the
   *   process. This property has no effect if
   *   `prop.Process.Create.STDERR_NUMBER` is set.
   * - `prop.Process.Create.BACKGROUND_BOOLEAN`: true if the process should run
   *   in the background. In this case the default input and output is
   *   `SDL_PROCESS_STDIO_nullptr` and the exitcode of the process is not
   *   available, and will always be 0. This is not required to launch a program
   *   asynchronously, this is for detaching a child process from its parent
   *   completely (a so-called "double fork" on Unix). Created processes run
   *   asynchronously by default, regardless of this property.
   * - `prop.Process.Create.CMDLINE_STRING`: a string containing the program to
   *   run and any parameters. This string is passed directly to `CreateProcess`
   *   on Windows, and does nothing on other platforms. This property is only
   *   important if you want to start programs that does non-standard
   *   command-line processing, and in most cases using
   *   `prop.Process.Create.ARGS_POINTER` is sufficient.
   *
   * On POSIX platforms, wait() and waitpid(-1, ...) should not be called, and
   * SIGCHLD should not be ignored or handled because those would prevent SDL
   * from properly tracking the lifetime of the underlying process. You should
   * use WaitProcess() instead.
   *
   * @param props the properties to use.
   * @post the newly created and running process, or nullptr if the process
   *       couldn't be created.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateProcess
   * @sa GetProcessProperties
   * @sa ReadProcess
   * @sa GetProcessInput
   * @sa GetProcessOutput
   * @sa KillProcess
   * @sa WaitProcess
   * @sa DestroyProcess
   */
  Process(PropertiesRef props);

  /// Destructor
  ~Process() { SDL_DestroyProcess(get()); }

  /// Assignment operator.
  constexpr Process& operator=(Process&& other) noexcept
  {
    swap(*this, other);
    return *this;
  }
};

/**
 * Create a new process.
 *
 * The path to the executable is supplied in args[0]. args[1..N] are additional
 * arguments passed on the command line of the new process, and the argument
 * list should be terminated with a nullptr, e.g.:
 *
 * ```c
 * const char *args[] = { "myprogram", "argument", nullptr };
 * ```
 *
 * Setting pipe_stdio to true is equivalent to setting
 * `prop.Process.Create.STDIN_NUMBER` and `prop.Process.Create.STDOUT_NUMBER` to
 * `PROCESS_STDIO_APP`, and will allow the use of ReadProcess() or
 * GetProcessInput() and GetProcessOutput().
 *
 * See CreateProcessWithProperties() for more details.
 *
 * @param args the path and arguments for the new process.
 * @param pipe_stdio true to create pipes to the process's standard input and
 *                   from the process's standard output, false for the process
 *                   to have no input and inherit the application's standard
 *                   output.
 * @returns the newly created and running process, or nullptr if the process
 *          couldn't be created.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateProcessWithProperties
 * @sa GetProcessProperties
 * @sa ReadProcess
 * @sa GetProcessInput
 * @sa GetProcessOutput
 * @sa KillProcess
 * @sa WaitProcess
 * @sa DestroyProcess
 */
inline Process CreateProcess(const char* const* args, bool pipe_stdio)
{
  return Process(args, pipe_stdio);
}

inline Process::Process(const char* const* args, bool pipe_stdio)
  : Process(SDL_CreateProcess(args, pipe_stdio))
{
}

inline Process::Process(PropertiesRef props)
  : Process(SDL_CreateProcessWithProperties(props))
{
}

/**
 * Create a new process with the specified properties.
 *
 * These are the supported properties:
 *
 * - `prop.Process.Create.ARGS_POINTER`: an array of strings containing the
 *   program to run, any arguments, and a nullptr pointer, e.g. const char
 *   *args[] = { "myprogram", "argument", nullptr }. This is a required
 *   property.
 * - `prop.Process.Create.ENVIRONMENT_POINTER`: an Environment pointer. If this
 *   property is set, it will be the entire environment for the process,
 *   otherwise the current environment is used.
 * - `prop.Process.Create.WORKING_DIRECTORY_STRING`: a UTF-8 encoded string
 *   representing the working directory for the process, defaults to the current
 *   working directory.
 * - `prop.Process.Create.STDIN_NUMBER`: an ProcessIO value describing where
 *   standard input for the process comes from, defaults to
 *   `SDL_PROCESS_STDIO_nullptr`.
 * - `prop.Process.Create.STDIN_POINTER`: an IOStream pointer used for standard
 *   input when `prop.Process.Create.STDIN_NUMBER` is set to
 *   `PROCESS_STDIO_REDIRECT`.
 * - `prop.Process.Create.STDOUT_NUMBER`: an ProcessIO value describing where
 *   standard output for the process goes to, defaults to
 *   `PROCESS_STDIO_INHERITED`.
 * - `prop.Process.Create.STDOUT_POINTER`: an IOStream pointer used for standard
 *   output when `prop.Process.Create.STDOUT_NUMBER` is set to
 *   `PROCESS_STDIO_REDIRECT`.
 * - `prop.Process.Create.STDERR_NUMBER`: an ProcessIO value describing where
 *   standard error for the process goes to, defaults to
 *   `PROCESS_STDIO_INHERITED`.
 * - `prop.Process.Create.STDERR_POINTER`: an IOStream pointer used for standard
 *   error when `prop.Process.Create.STDERR_NUMBER` is set to
 *   `PROCESS_STDIO_REDIRECT`.
 * - `prop.Process.Create.STDERR_TO_STDOUT_BOOLEAN`: true if the error output of
 *   the process should be redirected into the standard output of the process.
 *   This property has no effect if `prop.Process.Create.STDERR_NUMBER` is set.
 * - `prop.Process.Create.BACKGROUND_BOOLEAN`: true if the process should run in
 *   the background. In this case the default input and output is
 *   `SDL_PROCESS_STDIO_nullptr` and the exitcode of the process is not
 *   available, and will always be 0. This is not required to launch a program
 *   asynchronously, this is for detaching a child process from its parent
 *   completely (a so-called "double fork" on Unix). Created processes run
 *   asynchronously by default, regardless of this property.
 * - `prop.Process.Create.CMDLINE_STRING`: a string containing the program to
 *   run and any parameters. This string is passed directly to `CreateProcess`
 *   on Windows, and does nothing on other platforms. This property is only
 *   important if you want to start programs that does non-standard command-line
 *   processing, and in most cases using `prop.Process.Create.ARGS_POINTER` is
 *   sufficient.
 *
 * On POSIX platforms, wait() and waitpid(-1, ...) should not be called, and
 * SIGCHLD should not be ignored or handled because those would prevent SDL from
 * properly tracking the lifetime of the underlying process. You should use
 * WaitProcess() instead.
 *
 * @param props the properties to use.
 * @returns the newly created and running process, or nullptr if the process
 *          couldn't be created.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateProcess
 * @sa GetProcessProperties
 * @sa ReadProcess
 * @sa GetProcessInput
 * @sa GetProcessOutput
 * @sa KillProcess
 * @sa WaitProcess
 * @sa DestroyProcess
 */
inline Process CreateProcessWithProperties(PropertiesRef props)
{
  return Process(props);
}

/**
 * Properties for process creation.
 *
 * @sa CreateProcessWithProperties
 */
namespace prop::Process::Create {

constexpr auto ARGS_POINTER =
  SDL_PROP_PROCESS_CREATE_ARGS_POINTER; ///< Pointer to args.

constexpr auto ENVIRONMENT_POINTER =
  SDL_PROP_PROCESS_CREATE_ENVIRONMENT_POINTER; ///< Pointer to environment.

#if SDL_VERSION_ATLEAST(3, 4, 0)

constexpr auto WORKING_DIRECTORY_STRING =
  SDL_PROP_PROCESS_CREATE_WORKING_DIRECTORY_STRING; ///< String for working
                                                    ///< directory.

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

constexpr auto STDIN_NUMBER =
  SDL_PROP_PROCESS_CREATE_STDIN_NUMBER; ///< Stdin number.

constexpr auto STDIN_POINTER =
  SDL_PROP_PROCESS_CREATE_STDIN_POINTER; ///< Pointer to stdin.

constexpr auto STDOUT_NUMBER =
  SDL_PROP_PROCESS_CREATE_STDOUT_NUMBER; ///< Stdout number.

constexpr auto STDOUT_POINTER =
  SDL_PROP_PROCESS_CREATE_STDOUT_POINTER; ///< Pointer to stdout.

constexpr auto STDERR_NUMBER =
  SDL_PROP_PROCESS_CREATE_STDERR_NUMBER; ///< Stderr number.

constexpr auto STDERR_POINTER =
  SDL_PROP_PROCESS_CREATE_STDERR_POINTER; ///< Pointer to stderr.

constexpr auto STDERR_TO_STDOUT_BOOLEAN =
  SDL_PROP_PROCESS_CREATE_STDERR_TO_STDOUT_BOOLEAN; ///< Enable stderr to
                                                    ///< stdout.

constexpr auto BACKGROUND_BOOLEAN =
  SDL_PROP_PROCESS_CREATE_BACKGROUND_BOOLEAN; ///< Enable background.

#if SDL_VERSION_ATLEAST(3, 4, 0)

constexpr auto CMDLINE_STRING =
  SDL_PROP_PROCESS_CREATE_CMDLINE_STRING; ///< String for cmdline.

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

} // namespace prop::Process::Create

/**
 * Get the properties associated with a process.
 *
 * The following read-only properties are provided by SDL:
 *
 * - `prop.Process.PID_NUMBER`: the process ID of the process.
 * - `prop.Process.STDIN_POINTER`: an IOStream that can be used to write input
 *   to the process, if it was created with `prop.Process.Create.STDIN_NUMBER`
 *   set to `PROCESS_STDIO_APP`.
 * - `prop.Process.STDOUT_POINTER`: a non-blocking IOStream that can be used to
 *   read output from the process, if it was created with
 *   `prop.Process.Create.STDOUT_NUMBER` set to `PROCESS_STDIO_APP`.
 * - `prop.Process.STDERR_POINTER`: a non-blocking IOStream that can be used to
 *   read error output from the process, if it was created with
 *   `prop.Process.Create.STDERR_NUMBER` set to `PROCESS_STDIO_APP`.
 * - `prop.Process.BACKGROUND_BOOLEAN`: true if the process is running in the
 *   background.
 *
 * @param process the process to query.
 * @returns a valid property ID on success.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateProcess
 * @sa CreateProcessWithProperties
 */
inline PropertiesRef GetProcessProperties(ProcessRef process)
{
  return {CheckError(SDL_GetProcessProperties(process))};
}

inline PropertiesRef ProcessBase::GetProperties() const
{
  return SDL::GetProcessProperties(get());
}

/**
 * Properties for processes.
 *
 * Properties in subnamespaces `Create::` can be used in the properties passed
 * to CreateProcessWithProperties() to specify details about how the process
 * should be created, and properties without that prefix can be used to query
 * information about a process after it's created.
 *
 * @sa CreateProcessWithProperties
 * @sa Process.GetProperties
 */
namespace prop::Process {

constexpr auto PID_NUMBER = SDL_PROP_PROCESS_PID_NUMBER; ///< Pid number.

constexpr auto STDIN_POINTER =
  SDL_PROP_PROCESS_STDIN_POINTER; ///< Pointer to stdin.

constexpr auto STDOUT_POINTER =
  SDL_PROP_PROCESS_STDOUT_POINTER; ///< Pointer to stdout.

constexpr auto STDERR_POINTER =
  SDL_PROP_PROCESS_STDERR_POINTER; ///< Pointer to stderr.

constexpr auto BACKGROUND_BOOLEAN =
  SDL_PROP_PROCESS_BACKGROUND_BOOLEAN; ///< Background enabled.

} // namespace prop::Process

/**
 * Read all the output from a process.
 *
 * If a process was created with I/O enabled, you can use this function to read
 * the output. This function blocks until the process is complete, capturing all
 * output, and providing the process exit code.
 *
 * The data is allocated with a zero byte at the end (null terminated) for
 * convenience. This extra byte is not included in the value reported via
 * `datasize`.
 *
 * The data should be freed with free().
 *
 * @param process The process to read.
 * @param exitcode a pointer filled in with the process exit code if the process
 *                 has exited, may be nullptr.
 * @returns the data or nullptr on failure; call GetError() for more
 *          information.
 *
 * @threadsafety This function is not thread safe.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateProcess
 * @sa CreateProcessWithProperties
 * @sa DestroyProcess
 */
inline StringResult ReadProcess(ProcessRef process, int* exitcode = nullptr)
{
  size_t size = 0;
  auto data = static_cast<char*>(SDL_ReadProcess(process, &size, exitcode));
  return StringResult(CheckError(data), size);
}

inline StringResult ProcessBase::Read(int* exitcode)
{
  return SDL::ReadProcess(get(), exitcode);
}

/**
 * Get the IOStream associated with process standard input.
 *
 * The process must have been created with CreateProcess() and pipe_stdio set to
 * true, or with CreateProcessWithProperties() and
 * `prop.Process.Create.STDIN_NUMBER` set to `PROCESS_STDIO_APP`.
 *
 * Writing to this stream can return less data than expected if the process
 * hasn't read its input. It may be blocked waiting for its output to be read,
 * if so you may need to call GetProcessOutput() and read the output in parallel
 * with writing input.
 *
 * @param process The process to get the input stream for.
 * @returns the input stream or nullptr on failure; call GetError() for more
 *          information.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateProcess
 * @sa CreateProcessWithProperties
 * @sa GetProcessOutput
 */
inline IOStreamRef GetProcessInput(ProcessRef process)
{
  return {SDL_GetProcessInput(process)};
}

inline IOStreamRef ProcessBase::GetInput()
{
  return SDL::GetProcessInput(get());
}

/**
 * Get the IOStream associated with process standard output.
 *
 * The process must have been created with CreateProcess() and pipe_stdio set to
 * true, or with CreateProcessWithProperties() and
 * `prop.Process.Create.STDOUT_NUMBER` set to `PROCESS_STDIO_APP`.
 *
 * Reading from this stream can return 0 with GetIOStatus() returning
 * IO_STATUS_NOT_READY if no output is available yet.
 *
 * @param process The process to get the output stream for.
 * @returns the output stream or nullptr on failure; call GetError() for more
 *          information.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateProcess
 * @sa CreateProcessWithProperties
 * @sa GetProcessInput
 */
inline IOStreamRef GetProcessOutput(ProcessRef process)
{
  return {SDL_GetProcessOutput(process)};
}

inline IOStreamRef ProcessBase::GetOutput()
{
  return SDL::GetProcessOutput(get());
}

/**
 * Stop a process.
 *
 * @param process The process to stop.
 * @param force true to terminate the process immediately, false to try to stop
 *              the process gracefully. In general you should try to stop the
 *              process gracefully first as terminating a process may leave it
 *              with half-written data or in some other unstable state.
 * @throws Error on failure.
 *
 * @threadsafety This function is not thread safe.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateProcess
 * @sa CreateProcessWithProperties
 * @sa WaitProcess
 * @sa DestroyProcess
 */
inline void KillProcess(ProcessRef process, bool force)
{
  CheckError(SDL_KillProcess(process, force));
}

inline void ProcessBase::Kill(bool force) { SDL::KillProcess(get(), force); }

/**
 * Wait for a process to finish.
 *
 * This can be called multiple times to get the status of a process.
 *
 * The exit code will be the exit code of the process if it terminates normally,
 * a negative signal if it terminated due to a signal, or -255 otherwise. It
 * will not be changed if the process is still running.
 *
 * If you create a process with standard output piped to the application
 * (`pipe_stdio` being true) then you should read all of the process output
 * before calling WaitProcess(). If you don't do this the process might be
 * blocked indefinitely waiting for output to be read and WaitProcess() will
 * never return true;
 *
 * @param process The process to wait for.
 * @param block If true, block until the process finishes; otherwise, report on
 *              the process' status.
 * @param exitcode a pointer filled in with the process exit code if the process
 *                 has exited, may be nullptr.
 * @returns true if the process exited, false otherwise.
 *
 * @threadsafety This function is not thread safe.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateProcess
 * @sa CreateProcessWithProperties
 * @sa KillProcess
 * @sa DestroyProcess
 */
inline bool WaitProcess(ProcessRef process, bool block, int* exitcode)
{
  return SDL_WaitProcess(process, block, exitcode);
}

inline bool ProcessBase::Wait(bool block, int* exitcode)
{
  return SDL::WaitProcess(get(), block, exitcode);
}

/**
 * Destroy a previously created process object.
 *
 * Note that this does not stop the process, just destroys the SDL object used
 * to track it. If you want to stop the process you should use KillProcess().
 *
 * @param process The process object to destroy.
 *
 * @threadsafety This function is not thread safe.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateProcess
 * @sa CreateProcessWithProperties
 * @sa KillProcess
 */
inline void DestroyProcess(ProcessRaw process) { SDL_DestroyProcess(process); }

inline void ProcessBase::Destroy() { DestroyProcess(release()); }

/// @}

} // namespace SDL

#endif /* SDL3PP_PROCESS_H_ */
