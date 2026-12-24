#ifndef SDL3PP_THREAD_H_
#define SDL3PP_THREAD_H_

#include <SDL3/SDL_thread.h>
#include "SDL3pp_atomic.h"
#include "SDL3pp_properties.h"
#include "SDL3pp_stdinc.h"

namespace SDL {

/**
 * @defgroup CategoryThread Thread Management
 *
 * SDL offers cross-platform thread management functions. These are mostly
 * concerned with starting threads, setting their priority, and dealing with
 * their termination.
 *
 * In addition, there is support for Thread Local Storage (data that is unique
 * to each thread, but accessed from a single key).
 *
 * On platforms without thread support (such as Emscripten when built without
 * pthreads), these functions still exist, but things like CreateThread() will
 * report failure without doing anything.
 *
 * If you're going to work with threads, you almost certainly need to have a
 * good understanding of thread safety measures: locking and synchronization
 * mechanisms are handled by the functions in SDL3pp_mutex.h.
 *
 * @{
 */

// Forward decl
struct ThreadBase;

// Forward decl
struct Thread;

/// Alias to raw representation for Thread.
using ThreadRaw = SDL_Thread*;

/**
 * Reference for Thread.
 *
 * This does not take ownership!
 */
using ThreadRef = ResourceRefT<ThreadBase>;

/**
 * The SDL thread priority.
 *
 * SDL will make system changes as necessary in order to apply the thread
 * priority. Code which attempts to control thread state related to priority
 * should be aware that calling SetCurrentThreadPriority may alter such state.
 * SDL_HINT_THREAD_PRIORITY_POLICY can be used to control aspects of this
 * behavior.
 *
 * @since This enum is available since SDL 3.2.0.
 */
using ThreadPriority = SDL_ThreadPriority;

constexpr ThreadPriority THREAD_PRIORITY_LOW = SDL_THREAD_PRIORITY_LOW; ///< LOW

constexpr ThreadPriority THREAD_PRIORITY_NORMAL =
  SDL_THREAD_PRIORITY_NORMAL; ///< NORMAL

constexpr ThreadPriority THREAD_PRIORITY_HIGH =
  SDL_THREAD_PRIORITY_HIGH; ///< HIGH

constexpr ThreadPriority THREAD_PRIORITY_TIME_CRITICAL =
  SDL_THREAD_PRIORITY_TIME_CRITICAL; ///< TIME_CRITICAL

/**
 * The SDL thread state.
 *
 * The current state of a thread can be checked by calling GetThreadState.
 *
 * @since This enum is available since SDL 3.2.0.
 *
 * @sa GetThreadState
 */
using ThreadState = SDL_ThreadState;

constexpr ThreadState THREAD_UNKNOWN =
  SDL_THREAD_UNKNOWN; ///< The thread is not valid

constexpr ThreadState THREAD_ALIVE =
  SDL_THREAD_ALIVE; ///< The thread is currently running

constexpr ThreadState THREAD_DETACHED =
  SDL_THREAD_DETACHED; ///< The thread is detached and can't be waited on

/// The thread has finished and should be cleaned up with WaitThread()
constexpr ThreadState THREAD_COMPLETE = SDL_THREAD_COMPLETE;

/**
 * A unique numeric ID that identifies a thread.
 *
 * These are different from Thread objects, which are generally what an
 * application will operate on, but having a way to uniquely identify a thread
 * can be useful at times.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa GetThreadID
 * @sa GetCurrentThreadID
 */
using ThreadID = SDL_ThreadID;

/**
 * The function passed to CreateThread() as the new thread's entry point.
 *
 * @param data what was passed as `data` to CreateThread().
 * @returns a value that can be reported through WaitThread().
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using ThreadFunction = int(SDLCALL*)(void* data);

/**
 * The function passed to CreateThread() as the new thread's entry point.
 *
 * @returns a value that can be reported through WaitThread().
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa ThreadFunction
 */
using ThreadCB = std::function<int()>;

/**
 * The callback used to cleanup data passed to SetTLS.
 *
 * This is called when a thread exits, to allow an app to free any resources.
 *
 * @param value a pointer previously handed to SetTLS.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa SetTLS
 */
using TLSDestructorCallback = void(SDLCALL*)(void* value);

/**
 * Base class to Thread.
 *
 * @see Thread
 */
struct ThreadBase : ResourceBaseT<ThreadRaw>
{
  using ResourceBaseT::ResourceBaseT;

  /**
   * Let a thread clean up on exit without intervention.
   *
   * A thread may be "detached" to signify that it should not remain until
   * another thread has called WaitThread() on it. Detaching a thread is useful
   * for long-running threads that nothing needs to synchronize with or further
   * manage. When a detached thread is done, it simply goes away.
   *
   * There is no way to recover the return code of a detached thread. If you
   * need this, don't detach the thread and instead use WaitThread().
   *
   * Once a thread is detached, you should usually assume the Thread isn't safe
   * to reference again, as it will become invalid immediately upon the detached
   * thread's exit, instead of remaining until someone has called WaitThread()
   * to finally clean it up. As such, don't detach the same thread more than
   * once.
   *
   * If a thread has already exited when passed to DetachThread(), it will stop
   * waiting for a call to WaitThread() and clean up immediately. It is not safe
   * to detach a thread that might be used with WaitThread().
   *
   * You may not call WaitThread() on a thread that has been detached. Use
   * either that function or this one, but not both, or behavior is undefined.
   *
   * It is safe to pass nullptr to this function; it is a no-op.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateThread
   * @sa WaitThread
   */
  void Detach();

  /**
   * Get the thread name as it was specified in CreateThread().
   *
   * @returns a pointer to a UTF-8 string that names the specified thread, or
   *          nullptr if it doesn't have a name.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  const char* GetName() const;

  /**
   * Get the thread identifier for the specified thread.
   *
   * This thread identifier is as reported by the underlying operating system.
   * If SDL is running on a platform that does not support threads the return
   * value will always be zero.
   *
   * @returns the ID of the specified thread, or the ID of the current thread if
   *          `thread` is nullptr.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetCurrentThreadID
   */
  ThreadID GetID() const;

  /**
   * Set the priority for the current thread.
   *
   * Note that some platforms will not let you alter the priority (or at least,
   * promote the thread to a higher priority) at all, and some require you to be
   * an administrator account. Be prepared for this to fail.
   *
   * @param priority the ThreadPriority to set.
   * @throws Error on failure.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  static void SetCurrentPriority(ThreadPriority priority);

  /**
   * Wait for a thread to finish.
   *
   * Threads that haven't been detached will remain until this function cleans
   * them up. Not doing so is a resource leak.
   *
   * Once a thread has been cleaned up through this function, the Thread that
   * references it becomes invalid and should not be referenced again. As such,
   * only one thread may call WaitThread() on another.
   *
   * The return code from the thread function is placed in the area pointed to
   * by `status`, if `status` is not nullptr.
   *
   * You may not wait on a thread that has been used in a call to
   * DetachThread(). Use either that function or this one, but not both, or
   * behavior is undefined.
   *
   * It is safe to pass a nullptr thread to this function; it is a no-op.
   *
   * Note that the thread pointer is freed by this function and is not valid
   * afterward.
   *
   * @param status a pointer filled in with the value returned from the thread
   *               function by its 'return', or -1 if the thread has been
   *               detached or isn't valid, may be nullptr.
   *
   * @threadsafety It is safe to call this function from any thread, but only a
   *               single thread can wait any specific thread to finish.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateThread
   * @sa DetachThread
   */
  void Wait(int* status);

  /**
   * Get the current state of a thread.
   *
   * @returns the current state of a thread, or THREAD_UNKNOWN if the thread
   *          isn't valid.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa ThreadState
   */
  ThreadState GetState() const;
};

/**
 * The SDL thread object.
 *
 * These are opaque data.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa CreateThread
 * @sa WaitThread
 *
 * @cat resource
 */
struct Thread : ThreadBase
{
  using ThreadBase::ThreadBase;

  /**
   * Constructs from raw Thread.
   *
   * @param resource a ThreadRaw to be wrapped.
   *
   * This assumes the ownership, call release() if you need to take back.
   */
  constexpr explicit Thread(ThreadRaw resource) noexcept
    : ThreadBase(resource)
  {
  }

  /// Move constructor
  constexpr Thread(Thread&& other) noexcept
    : Thread(other.release())
  {
  }

  /**
   * Create a new thread with a default stack size.
   *
   * This is a convenience function, equivalent to calling
   * CreateThreadWithProperties with the following properties set:
   *
   * - `prop.Thread.Create.ENTRY_FUNCTION_POINTER`: `fn`
   * - `prop.Thread.Create.NAME_STRING`: `name`
   * - `prop.Thread.Create.USERDATA_POINTER`: `data`
   *
   * Note that this "function" is actually a macro that calls an internal
   * function with two extra parameters not listed here; they are hidden through
   * preprocessor macros and are needed to support various C runtimes at the
   * point of the function call. Language bindings that aren't using the C
   * headers will need to deal with this.
   *
   * Usually, apps should just call this function the same way on every platform
   * and let the macros hide the details.
   *
   * @param fn the ThreadFunction function to call in the new thread.
   * @param name the name of the thread.
   * @param data a pointer that is passed to `fn`.
   * @post an opaque pointer to the new thread object on success.
   * @throws Error on failure.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateThreadWithProperties
   * @sa WaitThread
   */
  Thread(ThreadFunction fn, StringParam name, void* data);

  /**
   * Create a new thread with a default stack size.
   *
   * This is a convenience function, equivalent to calling
   * CreateThreadWithProperties with the following properties set:
   *
   * - `prop.Thread.Create.ENTRY_FUNCTION_POINTER`: `fn`
   * - `prop.Thread.Create.NAME_STRING`: `name`
   * - `prop.Thread.Create.USERDATA_POINTER`: `data`
   *
   * Note that this "function" is actually a macro that calls an internal
   * function with two extra parameters not listed here; they are hidden through
   * preprocessor macros and are needed to support various C runtimes at the
   * point of the function call. Language bindings that aren't using the C
   * headers will need to deal with this.
   *
   * Usually, apps should just call this function the same way on every platform
   * and let the macros hide the details.
   *
   * @param fn the ThreadFunction function to call in the new thread.
   * @param name the name of the thread.
   * @post an opaque pointer to the new thread object on success.
   * @throws Error on failure.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateThreadWithProperties
   * @sa WaitThread
   */
  Thread(ThreadCB fn, StringParam name);

  /**
   * Create a new thread with with the specified properties.
   *
   * These are the supported properties:
   *
   * - `prop.Thread.Create.ENTRY_FUNCTION_POINTER`: an ThreadFunction value that
   *   will be called at the start of the new thread's life. Required.
   * - `prop.Thread.Create.NAME_STRING`: the name of the new thread, which might
   *   be available to debuggers. Optional, defaults to nullptr.
   * - `prop.Thread.Create.USERDATA_POINTER`: an arbitrary app-defined pointer,
   *   which is passed to the entry function on the new thread, as its only
   *   parameter. Optional, defaults to nullptr.
   * - `prop.Thread.Create.STACKSIZE_NUMBER`: the size, in bytes, of the new
   *   thread's stack. Optional, defaults to 0 (system-defined default).
   *
   * SDL makes an attempt to report `prop.Thread.Create.NAME_STRING` to the
   * system, so that debuggers can display it. Not all platforms support this.
   *
   * Thread naming is a little complicated: Most systems have very small limits
   * for the string length (Haiku has 32 bytes, Linux currently has 16, Visual
   * C++ 6.0 has _nine_!), and possibly other arbitrary rules. You'll have to
   * see what happens with your system's debugger. The name should be UTF-8 (but
   * using the naming limits of C identifiers is a better bet). There are no
   * requirements for thread naming conventions, so long as the string is
   * null-terminated UTF-8, but these guidelines are helpful in choosing a name:
   *
   * https://stackoverflow.com/questions/149932/naming-conventions-for-threads
   *
   * If a system imposes requirements, SDL will try to munge the string for it
   * (truncate, etc), but the original string contents will be available from
   * GetThreadName().
   *
   * The size (in bytes) of the new stack can be specified with
   * `prop.Thread.Create.STACKSIZE_NUMBER`. Zero means "use the system default"
   * which might be wildly different between platforms. x86 Linux generally
   * defaults to eight megabytes, an embedded device might be a few kilobytes
   * instead. You generally need to specify a stack that is a multiple of the
   * system's page size (in many cases, this is 4 kilobytes, but check your
   * system documentation).
   *
   * Note that this "function" is actually a macro that calls an internal
   * function with two extra parameters not listed here; they are hidden through
   * preprocessor macros and are needed to support various C runtimes at the
   * point of the function call. Language bindings that aren't using the C
   * headers will need to deal with this.
   *
   * The actual symbol in SDL is `SDL_CreateThreadWithPropertiesRuntime`, so
   * there is no symbol clash, but trying to load an SDL shared library and look
   * for "CreateThreadWithProperties" will fail.
   *
   * Usually, apps should just call this function the same way on every platform
   * and let the macros hide the details.
   *
   * @param props the properties to use.
   * @post an opaque pointer to the new thread object on success.
   * @throws Error on failure.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateThread
   * @sa WaitThread
   */
  Thread(PropertiesRef props);

  /// Destructor
  ~Thread() { SDL_DetachThread(get()); }

  /// Assignment operator.
  constexpr Thread& operator=(Thread&& other) noexcept
  {
    swap(*this, other);
    return *this;
  }
};

/**
 * Thread local storage ID.
 *
 * 0 is the invalid ID. An app can create these and then set data for these IDs
 * that is unique to each thread.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa GetTLS
 * @sa SetTLS
 */
using TLSID = AtomicInt;

/**
 * Create a new thread with a default stack size.
 *
 * This is a convenience function, equivalent to calling
 * CreateThreadWithProperties with the following properties set:
 *
 * - `prop.Thread.Create.ENTRY_FUNCTION_POINTER`: `fn`
 * - `prop.Thread.Create.NAME_STRING`: `name`
 * - `prop.Thread.Create.USERDATA_POINTER`: `data`
 *
 * Note that this "function" is actually a macro that calls an internal function
 * with two extra parameters not listed here; they are hidden through
 * preprocessor macros and are needed to support various C runtimes at the point
 * of the function call. Language bindings that aren't using the C headers will
 * need to deal with this.
 *
 * Usually, apps should just call this function the same way on every platform
 * and let the macros hide the details.
 *
 * @param fn the ThreadFunction function to call in the new thread.
 * @param name the name of the thread.
 * @param data a pointer that is passed to `fn`.
 * @returns an opaque pointer to the new thread object on success.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateThreadWithProperties
 * @sa WaitThread
 */
inline Thread CreateThread(ThreadFunction fn, StringParam name, void* data)
{
  return Thread(fn, name, data);
}

/**
 * Create a new thread with a default stack size.
 *
 * This is a convenience function, equivalent to calling
 * CreateThreadWithProperties with the following properties set:
 *
 * - `prop.Thread.Create.ENTRY_FUNCTION_POINTER`: `fn`
 * - `prop.Thread.Create.NAME_STRING`: `name`
 * - `prop.Thread.Create.USERDATA_POINTER`: `data`
 *
 * Note that this "function" is actually a macro that calls an internal function
 * with two extra parameters not listed here; they are hidden through
 * preprocessor macros and are needed to support various C runtimes at the point
 * of the function call. Language bindings that aren't using the C headers will
 * need to deal with this.
 *
 * Usually, apps should just call this function the same way on every platform
 * and let the macros hide the details.
 *
 * @param fn the ThreadFunction function to call in the new thread.
 * @param name the name of the thread.
 * @returns an opaque pointer to the new thread object on success.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateThreadWithProperties
 * @sa WaitThread
 */
inline Thread CreateThread(ThreadCB fn, StringParam name)
{
  return Thread(std::move(fn), name);
}

inline Thread::Thread(ThreadFunction fn, StringParam name, void* data)
  : Thread(CheckError(SDL_CreateThread(fn, name, data)))
{
}

inline Thread::Thread(ThreadCB fn, StringParam name)
  : Thread(&CallbackWrapper<ThreadCB>::CallOnce,
           name,
           CallbackWrapper<ThreadCB>::Wrap(std::move(fn)))
{
}

inline Thread::Thread(PropertiesRef props)
  : Thread(CheckError(SDL_CreateThreadWithProperties(props)))
{
}

/**
 * Create a new thread with with the specified properties.
 *
 * These are the supported properties:
 *
 * - `prop.Thread.Create.ENTRY_FUNCTION_POINTER`: an ThreadFunction value that
 *   will be called at the start of the new thread's life. Required.
 * - `prop.Thread.Create.NAME_STRING`: the name of the new thread, which might
 *   be available to debuggers. Optional, defaults to nullptr.
 * - `prop.Thread.Create.USERDATA_POINTER`: an arbitrary app-defined pointer,
 *   which is passed to the entry function on the new thread, as its only
 *   parameter. Optional, defaults to nullptr.
 * - `prop.Thread.Create.STACKSIZE_NUMBER`: the size, in bytes, of the new
 *   thread's stack. Optional, defaults to 0 (system-defined default).
 *
 * SDL makes an attempt to report `prop.Thread.Create.NAME_STRING` to the
 * system, so that debuggers can display it. Not all platforms support this.
 *
 * Thread naming is a little complicated: Most systems have very small limits
 * for the string length (Haiku has 32 bytes, Linux currently has 16, Visual C++
 * 6.0 has _nine_!), and possibly other arbitrary rules. You'll have to see what
 * happens with your system's debugger. The name should be UTF-8 (but using the
 * naming limits of C identifiers is a better bet). There are no requirements
 * for thread naming conventions, so long as the string is null-terminated
 * UTF-8, but these guidelines are helpful in choosing a name:
 *
 * https://stackoverflow.com/questions/149932/naming-conventions-for-threads
 *
 * If a system imposes requirements, SDL will try to munge the string for it
 * (truncate, etc), but the original string contents will be available from
 * GetThreadName().
 *
 * The size (in bytes) of the new stack can be specified with
 * `prop.Thread.Create.STACKSIZE_NUMBER`. Zero means "use the system default"
 * which might be wildly different between platforms. x86 Linux generally
 * defaults to eight megabytes, an embedded device might be a few kilobytes
 * instead. You generally need to specify a stack that is a multiple of the
 * system's page size (in many cases, this is 4 kilobytes, but check your system
 * documentation).
 *
 * Note that this "function" is actually a macro that calls an internal function
 * with two extra parameters not listed here; they are hidden through
 * preprocessor macros and are needed to support various C runtimes at the point
 * of the function call. Language bindings that aren't using the C headers will
 * need to deal with this.
 *
 * The actual symbol in SDL is `SDL_CreateThreadWithPropertiesRuntime`, so there
 * is no symbol clash, but trying to load an SDL shared library and look for
 * "CreateThreadWithProperties" will fail.
 *
 * Usually, apps should just call this function the same way on every platform
 * and let the macros hide the details.
 *
 * @param props the properties to use.
 * @returns an opaque pointer to the new thread object on success.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateThread
 * @sa WaitThread
 */
inline Thread CreateThreadWithProperties(PropertiesRef props)
{
  return Thread(props);
}

/**
 * Properties for CreateThreadWithProperties.
 *
 * These are properties that can be passed to CreateThreadWithProperties() in
 * the props parameter. See that function for details on what these properties
 * do and how to use them.
 *
 * @sa CreateThreadWithProperties
 */
namespace prop::Thread::Create {

constexpr auto ENTRY_FUNCTION_POINTER =
  SDL_PROP_THREAD_CREATE_ENTRY_FUNCTION_POINTER; ///< Pointer to entry function.

constexpr auto NAME_STRING =
  SDL_PROP_THREAD_CREATE_NAME_STRING; ///< String for name.

constexpr auto USERDATA_POINTER =
  SDL_PROP_THREAD_CREATE_USERDATA_POINTER; ///< Pointer to userdata.

constexpr auto STACKSIZE_NUMBER =
  SDL_PROP_THREAD_CREATE_STACKSIZE_NUMBER; ///< Number for stacksize.

} // namespace prop::Thread::Create

/**
 * Get the thread name as it was specified in CreateThread().
 *
 * @param thread the thread to query.
 * @returns a pointer to a UTF-8 string that names the specified thread, or
 *          nullptr if it doesn't have a name.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline const char* GetThreadName(ThreadRef thread)
{
  return SDL_GetThreadName(thread);
}

inline const char* ThreadBase::GetName() const
{
  return SDL::GetThreadName(get());
}

#if SDL_VERSION_ATLEAST(3, 5, 2)

/**
 * Get the thread name for the current thread.
 *
 * Thread names are always available for threads started through CreateThread()
 * or CreateThreadWithProperties(). For other threads, SDL will query the OS if
 * possible. This is not possible on every platform, and will return nullptr in
 * these cases.
 *
 * On supported platforms, and for SDL-created threads, this might still return
 * nullptr if there was an error, or the system is out of memory, etc.
 *
 * The returned string is owned by SDL and guaranteed to live until the calling
 * thread terminates. If it needs to be passed to another thread that might
 * outlive the caller's thread, you should make a copy of the string.
 *
 * @returns the name of the current thread, or nullptr if not available.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.6.0.
 *
 * @sa GetThreadName
 */
inline const char* GetCurrentThreadName() { return SDL_GetCurrentThreadName(); }

#endif // SDL_VERSION_ATLEAST(3, 5, 2)

/**
 * Get the thread identifier for the current thread.
 *
 * This thread identifier is as reported by the underlying operating system. If
 * SDL is running on a platform that does not support threads the return value
 * will always be zero.
 *
 * This function also returns a valid thread ID when called from the main
 * thread.
 *
 * @returns the ID of the current thread.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetThreadID
 */
inline ThreadID GetCurrentThreadID() { return SDL_GetCurrentThreadID(); }

/**
 * Get the thread identifier for the specified thread.
 *
 * This thread identifier is as reported by the underlying operating system. If
 * SDL is running on a platform that does not support threads the return value
 * will always be zero.
 *
 * @param thread the thread to query.
 * @returns the ID of the specified thread, or the ID of the current thread if
 *          `thread` is nullptr.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetCurrentThreadID
 */
inline ThreadID GetThreadID(ThreadRef thread)
{
  return SDL_GetThreadID(thread);
}

inline ThreadID ThreadBase::GetID() const { return SDL::GetThreadID(get()); }

/**
 * Set the priority for the current thread.
 *
 * Note that some platforms will not let you alter the priority (or at least,
 * promote the thread to a higher priority) at all, and some require you to be
 * an administrator account. Be prepared for this to fail.
 *
 * @param priority the ThreadPriority to set.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void SetCurrentThreadPriority(ThreadPriority priority)
{
  CheckError(SDL_SetCurrentThreadPriority(priority));
}

inline void ThreadBase::SetCurrentPriority(ThreadPriority priority)
{
  SDL::SetCurrentThreadPriority(priority);
}

/**
 * Wait for a thread to finish.
 *
 * Threads that haven't been detached will remain until this function cleans
 * them up. Not doing so is a resource leak.
 *
 * Once a thread has been cleaned up through this function, the Thread that
 * references it becomes invalid and should not be referenced again. As such,
 * only one thread may call WaitThread() on another.
 *
 * The return code from the thread function is placed in the area pointed to by
 * `status`, if `status` is not nullptr.
 *
 * You may not wait on a thread that has been used in a call to DetachThread().
 * Use either that function or this one, but not both, or behavior is undefined.
 *
 * It is safe to pass a nullptr thread to this function; it is a no-op.
 *
 * Note that the thread pointer is freed by this function and is not valid
 * afterward.
 *
 * @param thread the Thread pointer that was returned from the CreateThread()
 *               call that started this thread.
 * @param status a pointer filled in with the value returned from the thread
 *               function by its 'return', or -1 if the thread has been detached
 *               or isn't valid, may be nullptr.
 *
 * @threadsafety It is safe to call this function from any thread, but only a
 *               single thread can wait any specific thread to finish.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateThread
 * @sa DetachThread
 */
inline void WaitThread(ThreadRef thread, int* status)
{
  SDL_WaitThread(thread, status);
}

inline void ThreadBase::Wait(int* status) { SDL::WaitThread(get(), status); }

/**
 * Get the current state of a thread.
 *
 * @param thread the thread to query.
 * @returns the current state of a thread, or THREAD_UNKNOWN if the thread isn't
 *          valid.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa ThreadState
 */
inline ThreadState GetThreadState(ThreadRef thread)
{
  return SDL_GetThreadState(thread);
}

inline ThreadState ThreadBase::GetState() const
{
  return SDL::GetThreadState(get());
}

/**
 * Let a thread clean up on exit without intervention.
 *
 * A thread may be "detached" to signify that it should not remain until another
 * thread has called WaitThread() on it. Detaching a thread is useful for
 * long-running threads that nothing needs to synchronize with or further
 * manage. When a detached thread is done, it simply goes away.
 *
 * There is no way to recover the return code of a detached thread. If you need
 * this, don't detach the thread and instead use WaitThread().
 *
 * Once a thread is detached, you should usually assume the Thread isn't safe to
 * reference again, as it will become invalid immediately upon the detached
 * thread's exit, instead of remaining until someone has called WaitThread() to
 * finally clean it up. As such, don't detach the same thread more than once.
 *
 * If a thread has already exited when passed to DetachThread(), it will stop
 * waiting for a call to WaitThread() and clean up immediately. It is not safe
 * to detach a thread that might be used with WaitThread().
 *
 * You may not call WaitThread() on a thread that has been detached. Use either
 * that function or this one, but not both, or behavior is undefined.
 *
 * It is safe to pass nullptr to this function; it is a no-op.
 *
 * @param thread the Thread pointer that was returned from the CreateThread()
 *               call that started this thread.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateThread
 * @sa WaitThread
 */
inline void DetachThread(ThreadRaw thread) { SDL_DetachThread(thread); }

inline void ThreadBase::Detach() { DetachThread(release()); }

/**
 * Get the current thread's value associated with a thread local storage ID.
 *
 * @param id a pointer to the thread local storage ID, may not be nullptr.
 * @returns the value associated with the ID for the current thread or nullptr
 *          if no value has been set; call GetError() for more information.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetTLS
 */
inline void* GetTLS(TLSID* id) { return SDL_GetTLS(id); }

/**
 * Set the current thread's value associated with a thread local storage ID.
 *
 * If the thread local storage ID is not initialized (the value is 0), a new ID
 * will be created in a thread-safe way, so all calls using a pointer to the
 * same ID will refer to the same local storage.
 *
 * Note that replacing a value from a previous call to this function on the same
 * thread does _not_ call the previous value's destructor!
 *
 * `destructor` can be nullptr; it is assumed that `value` does not need to be
 * cleaned up if so.
 *
 * @param id a pointer to the thread local storage ID, may not be nullptr.
 * @param value the value to associate with the ID for the current thread.
 * @param destructor a function called when the thread exits, to free the value,
 *                   may be nullptr.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetTLS
 */
inline void SetTLS(TLSID* id,
                   const void* value,
                   TLSDestructorCallback destructor)
{
  CheckError(SDL_SetTLS(id, value, destructor));
}

/**
 * Cleanup all TLS data for this thread.
 *
 * If you are creating your threads outside of SDL and then calling SDL
 * functions, you should call this function before your thread exits, to
 * properly clean up SDL memory.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void CleanupTLS() { SDL_CleanupTLS(); }

/// @}

} // namespace SDL

#endif /* SDL3PP_THREAD_H_ */
