#ifndef SDL3PP_TIMER_H_
#define SDL3PP_TIMER_H_

#include <SDL3/SDL_timer.h>
#include "SDL3pp_stdinc.h"

namespace SDL {

/**
 * @defgroup CategoryTimer Timer Support
 *
 * SDL provides time management functionality. It is useful for dealing with
 * (usually) small durations of time.
 *
 * This is not to be confused with _calendar time_ management, which is provided
 * by [CategoryTime](#CategoryTime).
 *
 * This category covers measuring time elapsed (GetTicks(),
 * GetPerformanceCounter()), putting a thread to sleep for a certain amount of
 * time (Delay(), DelayNS(), DelayPrecise()), and firing a callback function
 * after a certain amount of time has elapsed (AddTimer(), etc).
 *
 * There are also useful macros to functions between time units, like
 * TimeFromPosix() and such.
 *
 * @{
 */

/**
 * Number of milliseconds in a second.
 *
 * This is always 1000.
 *
 * @since This constant is available since SDL 3.2.0.
 */
constexpr Uint32 MS_PER_SECOND = SDL_MS_PER_SECOND;

/**
 * Number of microseconds in a second.
 *
 * This is always 1000000.
 *
 * @since This constant is available since SDL 3.2.0.
 */
constexpr Uint32 US_PER_SECOND = SDL_US_PER_SECOND;

/**
 * Number of nanoseconds in a second.
 *
 * This is always 1000000000.
 *
 * @since This constant is available since SDL 3.2.0.
 */
constexpr Uint64 NS_PER_SECOND = SDL_NS_PER_SECOND;

/**
 * Number of nanoseconds in a millisecond.
 *
 * This is always 1000000.
 *
 * @since This constant is available since SDL 3.2.0.
 */
constexpr Uint32 NS_PER_MS = SDL_NS_PER_MS;

/**
 * Number of nanoseconds in a microsecond.
 *
 * This is always 1000.
 *
 * @since This constant is available since SDL 3.2.0.
 */
constexpr Uint32 NS_PER_US = SDL_NS_PER_US;

/**
 * Convert seconds to nanoseconds.
 *
 * This only converts whole numbers, not fractional seconds.
 *
 * @param S the number of seconds to convert.
 * @returns S, expressed in nanoseconds.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
constexpr Uint64 SecondsToNs(Number auto S) { return SDL_SECONDS_TO_NS(S); }

/**
 * Convert seconds to nanoseconds.
 *
 * This only converts whole numbers, not fractional seconds.
 *
 * @param time the number of seconds to convert.
 * @returns the converted Time.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
constexpr Time TimeFromPosix(Sint64 time)
{
  return Time::FromNS(SecondsToNs(time));
}

constexpr Time Time::FromPosix(Sint64 time)
{
  return Time::FromNS(SecondsToNs(time));
}

/**
 * Convert nanoseconds to seconds.
 *
 * This performs a division, so the results can be dramatically different if
 * `NS` is an integer or floating point value.
 *
 * @param NS the number of nanoseconds to convert.
 * @returns NS, expressed in seconds.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
constexpr auto NsToSeconds(Number auto NS) { return SDL_NS_TO_SECONDS(NS); }

/**
 * Convert nanoseconds to seconds.
 *
 * This only converts whole numbers, not fractional seconds.
 *
 * @param time the number of nanoseconds to convert.
 * @returns Posix time (in seconds).
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
constexpr Sint64 TimeToPosix(Time time) { return NsToSeconds(time.ToPosix()); }

constexpr Sint64 Time::ToPosix() const { return NsToSeconds(m_time.count()); }

/**
 * Convert milliseconds to nanoseconds.
 *
 * This only converts whole numbers, not fractional milliseconds.
 *
 * @param MS the number of milliseconds to convert.
 * @returns MS, expressed in nanoseconds.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
constexpr Uint64 MsToNs(Number auto MS) { return SDL_MS_TO_NS(MS); }

/**
 * Convert nanoseconds to milliseconds.
 *
 * This performs a division, so the results can be dramatically different if
 * `NS` is an integer or floating point value.
 *
 * @param NS the number of nanoseconds to convert.
 * @returns NS, expressed in milliseconds.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
constexpr auto NsToMs(Number auto NS) { return SDL_NS_TO_MS(NS); }

/**
 * Convert microseconds to nanoseconds.
 *
 * This only converts whole numbers, not fractional microseconds.
 *
 * @param US the number of microseconds to convert.
 * @returns US, expressed in nanoseconds.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
constexpr Uint64 UsToNs(Number auto US) { return SDL_US_TO_NS(US); }

/**
 * Convert nanoseconds to microseconds.
 *
 * This performs a division, so the results can be dramatically different if
 * `NS` is an integer or floating point value.
 *
 * @param NS the number of nanoseconds to convert.
 * @returns NS, expressed in microseconds.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
constexpr auto NsToUs(Number auto NS) { return SDL_NS_TO_US(NS); }

/**
 * Get the time elapsed since SDL library initialization.
 *
 * @returns a std::chrono::nanoseconds value representing the number of
 *          nanoseconds since the SDL library initialized.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetTicksMS
 * @sa GetTicksNS
 */
inline Nanoseconds GetTicks() { return Nanoseconds(SDL_GetTicksNS()); }

/**
 * Get the number of milliseconds that have elapsed since the SDL library
 * initialization.
 *
 * @returns an unsigned 64‑bit integer that represents the number of
 *          milliseconds that have elapsed since the SDL library was initialized
 *          (typically via a call to Init).
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetTicksNS
 */
inline Uint64 GetTicksMS() { return SDL_GetTicks(); }

/**
 * Get the number of nanoseconds since SDL library initialization.
 *
 * @returns an unsigned 64-bit value representing the number of nanoseconds
 *          since the SDL library initialized.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline Uint64 GetTicksNS() { return SDL_GetTicksNS(); }

/**
 * Get the current value of the high resolution counter.
 *
 * This function is typically used for profiling.
 *
 * The counter values are only meaningful relative to each other. Differences
 * between values can be converted to times by using GetPerformanceFrequency().
 *
 * @returns the current counter value.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetPerformanceFrequency
 */
inline Uint64 GetPerformanceCounter() { return SDL_GetPerformanceCounter(); }

/**
 * Get the count per second of the high resolution counter.
 *
 * @returns the frequency at which the result from GetPerformanceCounter is
 *          adjusted, measured in counts per second. This value is
 *          platform-dependent.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetPerformanceCounter
 */
inline Uint64 GetPerformanceFrequency()
{
  return SDL_GetPerformanceFrequency();
}

/**
 * Wait a specified number of milliseconds before returning.
 *
 * This function waits a specified number of milliseconds before returning. It
 * waits at least the specified time, but possibly longer due to OS scheduling.
 *
 * @param ms the number of milliseconds to delay.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa Delay(std::chrono::nanoseconds)
 * @sa DelayNS
 * @sa DelayPrecise
 */
inline void Delay(Uint32 ms) { SDL_Delay(ms); }

/**
 * Wait a specified duration before returning.
 *
 * This function waits a specified duration before returning. It
 * waits at least the specified time, but possibly longer due to OS scheduling.
 *
 * @param duration the duration to delay, with max precision in ns.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa DelayNS
 * @sa DelayPrecise(std::chrono::nanoseconds)
 */
inline void Delay(Nanoseconds duration) { SDL_DelayNS(duration.count()); }

/**
 * Wait a specified number of nanoseconds before returning.
 *
 * This function waits a specified number of nanoseconds before returning. It
 * waits at least the specified time, but possibly longer due to OS scheduling.
 *
 * @param ns the number of nanoseconds to delay.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa Delay
 * @sa DelayPrecise(std::chrono::nanoseconds)
 */
inline void DelayNS(Uint64 ns) { SDL_DelayNS(ns); }

/**
 * Wait a specified number of nanoseconds before returning.
 *
 * This function waits a specified number of nanoseconds before returning. It
 * will attempt to wait as close to the requested time as possible, busy waiting
 * if necessary, but could return later due to OS scheduling.
 *
 * @param ns the number of nanoseconds to delay.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa Delay
 * @sa DelayNS
 * @sa DelayPrecise(std::chrono::nanoseconds)
 */
inline void DelayPrecise(Uint64 ns) { SDL_DelayPrecise(ns); }

/**
 * Wait a specified duration before returning.
 *
 * This function waits a specified duration before returning. It
 * will attempt to wait as close to the requested time as possible, busy waiting
 * if necessary, but could return later due to OS scheduling.
 *
 * @param duration the duration to delay.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa Delay(Uint32)
 * @sa Delay(std::chrono::nanoseconds)
 * @sa DelayNS
 * @sa DelayPrecise(Uint64)
 */
inline void DelayPrecise(Nanoseconds duration)
{
  SDL_DelayPrecise(duration.count());
}

/**
 * Definition of the timer ID type.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using TimerID = SDL_TimerID;

/**
 * Function prototype for the millisecond timer callback function.
 *
 * The callback function is passed the current timer interval and returns the
 * next timer interval, in milliseconds. If the returned value is the same as
 * the one passed in, the periodic alarm continues, otherwise a new alarm is
 * scheduled. If the callback returns 0, the periodic alarm is canceled and will
 * be removed.
 *
 * @param userdata an arbitrary pointer provided by the app through AddTimer,
 *                 for its own use.
 * @param timerID the current timer being processed.
 * @param interval the current callback time interval.
 * @returns the new callback time interval, or 0 to disable further runs of the
 *          callback.
 *
 * @threadsafety SDL may call this callback at any time from a background
 *               thread; the application is responsible for locking resources
 *               the callback touches that need to be protected.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa AddTimer
 */
using MSTimerCallback = Uint32(SDLCALL*)(void* userdata,
                                         TimerID timerID,
                                         Uint32 interval);

/**
 * Function prototype for the nanosecond timer callback function.
 *
 * The callback function is passed the current timer interval and returns the
 * next timer interval, in nanoseconds. If the returned value is the same as the
 * one passed in, the periodic alarm continues, otherwise a new alarm is
 * scheduled. If the callback returns 0, the periodic alarm is canceled and will
 * be removed.
 *
 * @param userdata an arbitrary pointer provided by the app through AddTimer,
 *                 for its own use.
 * @param timerID the current timer being processed.
 * @param interval the current callback time interval.
 * @returns the new callback time interval, or 0 to disable further runs of the
 *          callback.
 *
 * @threadsafety SDL may call this callback at any time from a background
 *               thread; the application is responsible for locking resources
 *               the callback touches that need to be protected.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa AddTimer
 */
using NSTimerCallback = Uint64(SDLCALL*)(void* userdata,
                                         TimerID timerID,
                                         Uint64 interval);

/**
 * Function prototype for the nanosecond timer callback function.
 *
 * The callback function is passed the current timer interval and returns the
 * next timer interval, in nanoseconds. If the returned value is the same as the
 * one passed in, the periodic alarm continues, otherwise a new alarm is
 * scheduled. If the callback returns 0, the periodic alarm is canceled and will
 * be removed.
 *
 * @param timerID the current timer being processed.
 * @param interval the current callback time interval.
 * @returns the new callback time interval, or 0 to disable further runs of the
 *          callback.
 *
 * @threadsafety SDL may call this callback at any time from a background
 *               thread; the application is responsible for locking resources
 *               the callback touches that need to be protected.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @cat listener-callback
 *
 * @sa AddTimer
 *
 * @sa NSTimerCallback
 */
struct TimerCB : LightweightCallbackT<TimerCB, Uint64, TimerID, Uint64>
{
  /// ctor
  template<std::invocable<TimerID, Nanoseconds> F>
  TimerCB(const F& func)
    : LightweightCallbackT<TimerCB, Uint64, TimerID, Uint64>(func)
  {
  }

  /// @private
  template<std::invocable<TimerID, Nanoseconds> F>
  static Uint64 doCall(F& func, TimerID timerID, Uint64 interval)
  {
    return func(timerID, std::chrono::nanoseconds(interval)).count();
  }
};

/**
 * Call a callback function at a future time.
 *
 * The callback function is passed the current timer interval and the user
 * supplied parameter from the AddTimer() call and should return the next timer
 * interval. If the value returned from the callback is 0, the timer is canceled
 * and will be removed.
 *
 * The callback is run on a separate thread, and for short timeouts can
 * potentially be called before this function returns.
 *
 * Timers take into account the amount of time it took to execute the callback.
 * For example, if the callback took 250 ms to execute and returned 1000 (ms),
 * the timer would only wait another 750 ms before its next iteration.
 *
 * Timing may be inexact due to OS scheduling. Be sure to note the current time
 * with GetTicksNS() or GetPerformanceCounter() in case your callback needs to
 * adjust for variances.
 *
 * @param interval the timer delay, in std::chrono::nanoseconds, passed to
 *                 `callback`.
 * @param callback the NSTimerCallback function to call when the specified
 *                 `interval` elapses.
 * @param userdata a pointer that is passed to `callback`.
 * @returns a timer ID or 0 on failure; call GetError() for more information.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa AddTimer(std::chrono::nanoseconds, NSTimerCallback, void*)
 * @sa AddTimer(std::chrono::nanoseconds, TimerCB)
 * @sa RemoveTimer
 */
inline TimerID AddTimer(Milliseconds interval,
                        MSTimerCallback callback,
                        void* userdata)
{
  return SDL_AddTimer(Uint32(interval.count()), callback, userdata);
}

/**
 * Call a callback function at a future time.
 *
 * The callback function is passed the current timer interval and the user
 * supplied parameter from the AddTimer() call and should return the next timer
 * interval. If the value returned from the callback is 0, the timer is canceled
 * and will be removed.
 *
 * The callback is run on a separate thread, and for short timeouts can
 * potentially be called before this function returns.
 *
 * Timers take into account the amount of time it took to execute the callback.
 * For example, if the callback took 250 ns to execute and returned 1000 (ns),
 * the timer would only wait another 750 ns before its next iteration.
 *
 * Timing may be inexact due to OS scheduling. Be sure to note the current time
 * with GetTicksNS() or GetPerformanceCounter() in case your callback needs to
 * adjust for variances.
 *
 * @param interval the timer delay, in std::chrono::nanoseconds, passed to
 *                 `callback`.
 * @param callback the NSTimerCallback function to call when the specified
 *                 `interval` elapses.
 * @param userdata a pointer that is passed to `callback`.
 * @returns a timer ID.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa AddTimer(std::chrono::milliseconds, MSTimerCallback, void*)
 * @sa AddTimer(std::chrono::nanoseconds, TimerCB)
 * @sa RemoveTimer
 */
inline TimerID AddTimer(Nanoseconds interval,
                        NSTimerCallback callback,
                        void* userdata)
{
  return CheckError(SDL_AddTimerNS(interval.count(), callback, userdata));
}

/**
 * Call a callback function at a future time.
 *
 * The callback function is passed the current timer interval and the user
 * supplied parameter from the AddTimer() call and should return the next timer
 * interval. If the value returned from the callback is 0, the timer is canceled
 * and will be removed.
 *
 * The callback is run on a separate thread, and for short timeouts can
 * potentially be called before this function returns.
 *
 * Timers take into account the amount of time it took to execute the callback.
 * For example, if the callback took 250 ns to execute and returned 1000 (ns),
 * the timer would only wait another 750 ns before its next iteration.
 *
 * Timing may be inexact due to OS scheduling. Be sure to note the current time
 * with GetTicksNS() or GetPerformanceCounter() in case your callback needs to
 * adjust for variances.
 *
 * @param interval the timer delay, in std::chrono::nanoseconds, passed to
 * `callback`.
 * @param callback the TimerCB function to call when the specified
 *                 `interval` elapses.
 * @returns a timer ID.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @cat listener-callback
 *
 * @sa listener-callback
 * @sa AddTimer(std::chrono::milliseconds, MSTimerCallback, void*)
 * @sa AddTimer(std::chrono::nanoseconds, NSTimerCallback, void*)
 * @sa RemoveTimer()
 */
inline TimerID AddTimer(Nanoseconds interval, TimerCB callback)
{
  return SDL_AddTimerNS(interval.count(), callback.wrapper, callback.data);
}

/**
 * Remove a timer created with AddTimer().
 *
 * @param id the ID of the timer to remove.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa AddTimer
 */
inline void RemoveTimer(TimerID id) { CheckError(SDL_RemoveTimer(id)); }

/// @}

} // namespace SDL

#endif /* SDL3PP_TIMER_H_ */
