#ifndef SDL3PP_VIDEO_H_
#define SDL3PP_VIDEO_H_

#include <SDL3/SDL_video.h>
#include "SDL3pp_properties.h"
#include "SDL3pp_rect.h"
#include "SDL3pp_surface.h"

namespace SDL {

/**
 * @defgroup CategoryVideo Display and Window Management
 *
 * SDL's video subsystem is largely interested in abstracting window management
 * from the underlying operating system. You can create windows, manage them in
 * various ways, set them fullscreen, and get events when interesting things
 * happen with them, such as the mouse or keyboard interacting with a window.
 *
 * The video subsystem is also interested in abstracting away some
 * platform-specific differences in OpenGL: context creation, swapping buffers,
 * etc. This may be crucial to your app, but also you are not required to use
 * OpenGL at all. In fact, SDL can provide rendering to those windows as well,
 * either with an easy-to-use [2D
 * API](https://wiki.libsdl.org/SDL3/CategoryRender) or with a more-powerful
 * [GPU API](https://wiki.libsdl.org/SDL3/CategoryGPU) . Of course, it can
 * simply get out of your way and give you the window handles you need to use
 * Vulkan, Direct3D, Metal, or whatever else you like directly, too.
 *
 * The video subsystem covers a lot of functionality, out of necessity, so it is
 * worth perusing the list of functions just to see what's available, but most
 * apps can get by with simply creating a window and listening for events, so
 * start with CreateWindow() and PollEvent().
 *
 * @{
 */

/// Alias to raw representation for Display.
using DisplayID = SDL_DisplayID;

// Forward decl
struct Display;

// Forward decl
struct WindowBase;

// Forward decl
struct Window;

/// Alias to raw representation for Window.
using WindowRaw = SDL_Window*;

/**
 * Reference for Window.
 *
 * This does not take ownership!
 */
using WindowRef = ResourceRefT<WindowBase>;

// Forward decl
struct GLContext;

/// Alias to raw representation for GLContext.
using GLContextRaw = SDL_GLContext;

// Forward decl
struct GLContextScoped;

/**
 * Reference for GLContext.
 *
 * This does not take ownership!
 */
using GLContextRef = GLContext;

// Forward decl
struct RendererBase;

// Forward decl
struct Renderer;

/**
 * Reference for Renderer.
 *
 * This does not take ownership!
 */
using RendererRef = ResourceRefT<RendererBase>;

/**
 * Display orientation values; the way a display is rotated.
 *
 * @since This enum is available since SDL 3.2.0.
 */
using DisplayOrientation = SDL_DisplayOrientation;

constexpr DisplayOrientation ORIENTATION_UNKNOWN =
  SDL_ORIENTATION_UNKNOWN; ///< The display orientation can't be determined

/**
 * The display is in landscape mode, with the right side up, relative to
 * portrait mode
 */
constexpr DisplayOrientation ORIENTATION_LANDSCAPE = SDL_ORIENTATION_LANDSCAPE;

/**
 * The display is in landscape mode, with the left side up, relative to portrait
 * mode
 */
constexpr DisplayOrientation ORIENTATION_LANDSCAPE_FLIPPED =
  SDL_ORIENTATION_LANDSCAPE_FLIPPED;

constexpr DisplayOrientation ORIENTATION_PORTRAIT =
  SDL_ORIENTATION_PORTRAIT; ///< The display is in portrait mode

constexpr DisplayOrientation ORIENTATION_PORTRAIT_FLIPPED =
  SDL_ORIENTATION_PORTRAIT_FLIPPED; ///< The display is in portrait mode, upside
                                    ///< down

/**
 * The structure that defines a display mode.
 *
 * @since This struct is available since SDL 3.2.0.
 *
 * @sa GetFullscreenDisplayModes
 * @sa GetDesktopDisplayMode
 * @sa GetCurrentDisplayMode
 * @sa SetWindowFullscreenMode
 * @sa GetWindowFullscreenMode
 */
using DisplayMode = SDL_DisplayMode;

/**
 * This is a unique ID for a display for the time it is connected to the system,
 * and is never reused for the lifetime of the application.
 *
 * If the display is disconnected and reconnected, it will get a new ID.
 *
 * The value 0 is an invalid ID.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
class Display
{
  DisplayID m_displayID;

public:
  /**
   * Wraps Display.
   *
   * @param displayID the value to be wrapped
   */
  constexpr Display(DisplayID displayID = {}) noexcept
    : m_displayID(displayID)
  {
  }

  /**
   * Unwraps to the underlying Display.
   *
   * @returns the underlying DisplayID.
   */
  constexpr operator DisplayID() const noexcept { return m_displayID; }

  /**
   * Return the primary display.
   *
   * @returns the instance ID of the primary display on success.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplays
   */
  static Display GetPrimary();

  /**
   * Get the display containing a point.
   *
   * @param point the point to query.
   * @returns the instance ID of the display containing the point or 0 on
   *          failure; call GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplayBounds
   * @sa GetDisplays
   */
  static Display GetForPoint(const PointRaw& point);

  /**
   * Get the display primarily containing a rect.
   *
   * @param rect the rect to query.
   * @returns the instance ID of the display entirely containing the rect or
   *          closest to the center of the rect on success.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplayBounds
   * @sa GetDisplays
   */
  static Display GetForRect(const RectRaw& rect);

  /**
   * Get the properties associated with a display.
   *
   * The following read-only properties are provided by SDL:
   *
   * - `prop.Display.HDR_ENABLED_BOOLEAN`: true if the display has HDR headroom
   *   above the SDR white point. This is for informational and diagnostic
   *   purposes only, as not all platforms provide this information at the
   *   display level.
   *
   * On KMS/DRM:
   *
   * - `prop.Display.KMSDRM_PANEL_ORIENTATION_NUMBER`: the "panel orientation"
   *   property for the display in degrees of clockwise rotation. Note that this
   *   is provided only as a hint, and the application is responsible for any
   *   coordinate transformations needed to conform to the requested display
   *   orientation.
   *
   * On Wayland:
   *
   * - `prop.Display.WAYLAND_WL_OUTPUT_POINTER`: the wl_output associated with
   *   the display
   *
   * On Windows:
   *
   * - `prop.Display.WINDOWS_HMONITOR_POINTER`: the monitor handle (HMONITOR)
   *   associated with the display
   *
   * @returns a valid property ID on success.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  PropertiesRef GetProperties() const;

  /**
   * Get the name of a display in UTF-8 encoding.
   *
   * @returns the name of a display or nullptr on failure; call GetError() for
   *          more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplays
   */
  const char* GetName() const;

  /**
   * Get the desktop area represented by a display.
   *
   * The primary display is often located at (0,0), but may be placed at a
   * different location depending on monitor layout.
   *
   * @returns the Rect structure filled in with the display bounds.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplayUsableBounds
   * @sa GetDisplays
   */
  Rect GetBounds() const;

  /**
   * Get the usable desktop area represented by a display, in screen
   * coordinates.
   *
   * This is the same area as GetDisplayBounds() reports, but with portions
   * reserved by the system removed. For example, on Apple's macOS, this
   * subtracts the area occupied by the menu bar and dock.
   *
   * Setting a window to be fullscreen generally bypasses these unusable areas,
   * so these are good guidelines for the maximum space available to a
   * non-fullscreen window.
   *
   * @returns the Rect structure filled in with the display bounds.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplayBounds
   * @sa GetDisplays
   */
  Rect GetUsableBounds() const;

  /**
   * Get the orientation of a display when it is unrotated.
   *
   * @returns the DisplayOrientation enum value of the display, or
   *          `ORIENTATION_UNKNOWN` if it isn't available.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplays
   */
  DisplayOrientation GetNaturalOrientation() const;

  /**
   * Get the orientation of a display.
   *
   * @returns the DisplayOrientation enum value of the display, or
   *          `ORIENTATION_UNKNOWN` if it isn't available.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplays
   */
  DisplayOrientation GetCurrentOrientation() const;

  /**
   * Get the content scale of a display.
   *
   * The content scale is the expected scale for content based on the DPI
   * settings of the display. For example, a 4K display might have a 2.0 (200%)
   * display scale, which means that the user expects UI elements to be twice as
   * big on this display, to aid in readability.
   *
   * After window creation, GetWindowDisplayScale() should be used to query the
   * content scale factor for individual windows instead of querying the display
   * for a window and calling this function, as the per-window content scale
   * factor may differ from the base value of the display it is on, particularly
   * on high-DPI and/or multi-monitor desktop configurations.
   *
   * @returns the content scale of the display, or 0.0f on failure; call
   *          GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowDisplayScale
   * @sa GetDisplays
   */
  float GetContentScale() const;

  /**
   * Get a list of fullscreen display modes available on a display.
   *
   * The display modes are sorted in this priority:
   *
   * - w -> largest to smallest
   * - h -> largest to smallest
   * - bits per pixel -> more colors to fewer colors
   * - packed pixel layout -> largest to smallest
   * - refresh rate -> highest to lowest
   * - pixel density -> lowest to highest
   *
   * @returns a nullptr terminated array of display mode pointers or nullptr on
   *          failure; call GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplays
   */
  OwnArray<DisplayMode*> GetFullscreenModes() const;

  /**
   * Get the closest match to the requested display mode.
   *
   * The available display modes are scanned and `closest` is filled in with the
   * closest mode matching the requested mode and returned. The mode format and
   * refresh rate default to the desktop mode if they are set to 0. The modes
   * are scanned with size being first priority, format being second priority,
   * and finally checking the refresh rate. If all the available modes are too
   * small, then false is returned.
   *
   * @param size the width and height in pixels of the desired display mode.
   * @param refresh_rate the refresh rate of the desired display mode, or 0.0f
   *                     for the desktop refresh rate.
   * @param include_high_density_modes boolean to include high density modes in
   *                                   the search.
   * @returns the closest display mode equal to or larger than the desired mode.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplays
   * @sa GetFullscreenDisplayModes
   */
  DisplayMode GetClosestFullscreenMode(const PointRaw& size,
                                       float refresh_rate,
                                       bool include_high_density_modes) const;

  /**
   * Get information about the desktop's display mode.
   *
   * There's a difference between this function and GetCurrentDisplayMode() when
   * SDL runs fullscreen and has changed the resolution. In that case this
   * function will return the previous native display mode, and not the current
   * display mode.
   *
   * @returns a pointer to the desktop display mode or nullptr on failure; call
   *          GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetCurrentDisplayMode
   * @sa GetDisplays
   */
  const DisplayMode& GetDesktopMode() const;

  /**
   * Get information about the current display mode.
   *
   * There's a difference between this function and GetDesktopDisplayMode() when
   * SDL runs fullscreen and has changed the resolution. In that case this
   * function will return the current display mode, and not the previous native
   * display mode.
   *
   * @returns a pointer to the desktop display mode or nullptr on failure; call
   *          GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDesktopDisplayMode
   * @sa GetDisplays
   */
  const DisplayMode& GetCurrentMode() const;
};

/**
 * This is a unique ID for a window.
 *
 * The value 0 is an invalid ID.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using WindowID = SDL_WindowID;

namespace prop::Global {

/**
 * The pointer to the global `wl_display` object used by the Wayland video
 * backend.
 *
 * Can be set before the video subsystem is initialized to import an external
 * `wl_display` object from an application or toolkit for use in SDL, or read
 * after initialization to export the `wl_display` used by the Wayland video
 * backend. Setting this property after the video subsystem has been initialized
 * has no effect, and reading it when the video subsystem is uninitialized will
 * either return the user provided value, if one was set prior to
 * initialization, or nullptr. See docs/README-wayland.md for more information.
 *
 * @since This constant is available since SDL 3.2.0.
 */
constexpr auto VIDEO_WAYLAND_WL_DISPLAY_POINTER =
  SDL_PROP_GLOBAL_VIDEO_WAYLAND_WL_DISPLAY_POINTER;

} // namespace prop::Global

/**
 * System theme.
 *
 * @since This enum is available since SDL 3.2.0.
 */
using SystemTheme = SDL_SystemTheme;

constexpr SystemTheme SYSTEM_THEME_UNKNOWN =
  SDL_SYSTEM_THEME_UNKNOWN; ///< Unknown system theme

constexpr SystemTheme SYSTEM_THEME_LIGHT =
  SDL_SYSTEM_THEME_LIGHT; ///< Light colored system theme

constexpr SystemTheme SYSTEM_THEME_DARK =
  SDL_SYSTEM_THEME_DARK; ///< Dark colored system theme

/**
 * Internal display mode data.
 *
 * This lives as a field in DisplayMode, as opaque data.
 *
 * @since This struct is available since SDL 3.2.0.
 *
 * @sa DisplayMode
 */
using DisplayModeData = SDL_DisplayModeData;

/**
 * The flags on a window.
 *
 * These cover a lot of true/false, or on/off, window state. Some of it is
 * immutable after being set through CreateWindow(), some of it can be changed
 * on existing windows by the app, and some of it might be altered by the user
 * or system outside of the app's control.
 *
 * When creating windows with `WINDOW_RESIZABLE`, SDL will constrain resizable
 * windows to the dimensions recommended by the compositor to fit it within the
 * usable desktop space, although some compositors will do this automatically
 * without intervention as well. Use `SetWindowResizable` after creation instead
 * if you wish to create a window with a specific size.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa GetWindowFlags
 */
using WindowFlags = Uint64;

constexpr WindowFlags WINDOW_FULLSCREEN =
  SDL_WINDOW_FULLSCREEN; ///< window is in fullscreen mode

constexpr WindowFlags WINDOW_OPENGL =
  SDL_WINDOW_OPENGL; ///< window usable with OpenGL context

constexpr WindowFlags WINDOW_OCCLUDED =
  SDL_WINDOW_OCCLUDED; ///< window is occluded

/**
 * window is neither mapped onto the desktop nor shown in the
 * taskbar/dock/window list; ShowWindow() is required for it to become visible
 */
constexpr WindowFlags WINDOW_HIDDEN = SDL_WINDOW_HIDDEN;

constexpr WindowFlags WINDOW_BORDERLESS =
  SDL_WINDOW_BORDERLESS; ///< no window decoration

constexpr WindowFlags WINDOW_RESIZABLE =
  SDL_WINDOW_RESIZABLE; ///< window can be resized

constexpr WindowFlags WINDOW_MINIMIZED =
  SDL_WINDOW_MINIMIZED; ///< window is minimized

constexpr WindowFlags WINDOW_MAXIMIZED =
  SDL_WINDOW_MAXIMIZED; ///< window is maximized

constexpr WindowFlags WINDOW_MOUSE_GRABBED =
  SDL_WINDOW_MOUSE_GRABBED; ///< window has grabbed mouse input

constexpr WindowFlags WINDOW_INPUT_FOCUS =
  SDL_WINDOW_INPUT_FOCUS; ///< window has input focus

constexpr WindowFlags WINDOW_MOUSE_FOCUS =
  SDL_WINDOW_MOUSE_FOCUS; ///< window has mouse focus

constexpr WindowFlags WINDOW_EXTERNAL =
  SDL_WINDOW_EXTERNAL; ///< window not created by SDL

constexpr WindowFlags WINDOW_MODAL = SDL_WINDOW_MODAL; ///< window is modal

/// window uses high pixel density back buffer if possible
constexpr WindowFlags WINDOW_HIGH_PIXEL_DENSITY = SDL_WINDOW_HIGH_PIXEL_DENSITY;

/// window has mouse captured (unrelated to MOUSE_GRABBED)
constexpr WindowFlags WINDOW_MOUSE_CAPTURE = SDL_WINDOW_MOUSE_CAPTURE;

constexpr WindowFlags WINDOW_MOUSE_RELATIVE_MODE =
  SDL_WINDOW_MOUSE_RELATIVE_MODE; ///< window has relative mode enabled

constexpr WindowFlags WINDOW_ALWAYS_ON_TOP =
  SDL_WINDOW_ALWAYS_ON_TOP; ///< window should always be above others

/**
 * window should be treated as a utility window, not showing in the task bar and
 * window list
 */
constexpr WindowFlags WINDOW_UTILITY = SDL_WINDOW_UTILITY;

/**
 * window should be treated as a tooltip and does not get mouse or keyboard
 * focus, requires a parent window
 */
constexpr WindowFlags WINDOW_TOOLTIP = SDL_WINDOW_TOOLTIP;

/// window should be treated as a popup menu, requires a parent window
constexpr WindowFlags WINDOW_POPUP_MENU = SDL_WINDOW_POPUP_MENU;

constexpr WindowFlags WINDOW_KEYBOARD_GRABBED =
  SDL_WINDOW_KEYBOARD_GRABBED; ///< window has grabbed keyboard input

#if SDL_VERSION_ATLEAST(3, 4, 0)

/// window is in fill-document mode (Emscripten only), since SDL 3.4.0
constexpr WindowFlags WINDOW_FILL_DOCUMENT = SDL_WINDOW_FILL_DOCUMENT;

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

constexpr WindowFlags WINDOW_VULKAN =
  SDL_WINDOW_VULKAN; ///< window usable for Vulkan surface

constexpr WindowFlags WINDOW_METAL =
  SDL_WINDOW_METAL; ///< window usable for Metal view

constexpr WindowFlags WINDOW_TRANSPARENT =
  SDL_WINDOW_TRANSPARENT; ///< window with transparent buffer

constexpr WindowFlags WINDOW_NOT_FOCUSABLE =
  SDL_WINDOW_NOT_FOCUSABLE; ///< window should not be focusable

/**
 * Window flash operation.
 *
 * @since This enum is available since SDL 3.2.0.
 */
using FlashOperation = SDL_FlashOperation;

constexpr FlashOperation FLASH_CANCEL =
  SDL_FLASH_CANCEL; ///< Cancel any window flash state

constexpr FlashOperation FLASH_BRIEFLY =
  SDL_FLASH_BRIEFLY; ///< Flash the window briefly to get attention

constexpr FlashOperation FLASH_UNTIL_FOCUSED =
  SDL_FLASH_UNTIL_FOCUSED; ///< Flash the window until it gets focus

/**
 * Possible return values from the HitTest callback.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This enum is available since SDL 3.2.0.
 *
 * @sa HitTest
 * @sa HitTestCB
 */
using HitTestResult = SDL_HitTestResult;

constexpr HitTestResult HITTEST_NORMAL =
  SDL_HITTEST_NORMAL; ///< Region is normal. No special properties.

constexpr HitTestResult HITTEST_DRAGGABLE =
  SDL_HITTEST_DRAGGABLE; ///< Region can drag entire window.

constexpr HitTestResult HITTEST_RESIZE_TOPLEFT =
  SDL_HITTEST_RESIZE_TOPLEFT; ///< Region is the resizable top-left corner
                              ///< border.

constexpr HitTestResult HITTEST_RESIZE_TOP =
  SDL_HITTEST_RESIZE_TOP; ///< Region is the resizable top border.

constexpr HitTestResult HITTEST_RESIZE_TOPRIGHT =
  SDL_HITTEST_RESIZE_TOPRIGHT; ///< Region is the resizable top-right corner
                               ///< border.

constexpr HitTestResult HITTEST_RESIZE_RIGHT =
  SDL_HITTEST_RESIZE_RIGHT; ///< Region is the resizable right border.

/// Region is the resizable bottom-right corner border.
constexpr HitTestResult HITTEST_RESIZE_BOTTOMRIGHT =
  SDL_HITTEST_RESIZE_BOTTOMRIGHT;

constexpr HitTestResult HITTEST_RESIZE_BOTTOM =
  SDL_HITTEST_RESIZE_BOTTOM; ///< Region is the resizable bottom border.

constexpr HitTestResult HITTEST_RESIZE_BOTTOMLEFT =
  SDL_HITTEST_RESIZE_BOTTOMLEFT; ///< Region is the resizable bottom-left corner
                                 ///< border.

constexpr HitTestResult HITTEST_RESIZE_LEFT =
  SDL_HITTEST_RESIZE_LEFT; ///< Region is the resizable left border.

/**
 * Callback used for hit-testing.
 *
 * @param win the Window where hit-testing was set on.
 * @param area an Point which should be hit-tested.
 * @param data what was passed as `callback_data` to SetWindowHitTest().
 * @returns an HitTestResult value.
 *
 * @sa SetWindowHitTest
 */
using HitTest = HitTestResult(SDLCALL*)(WindowRaw win,
                                        const PointRaw* area,
                                        void* data);

/**
 * Callback used for hit-testing.
 *
 * @param win the Window where hit-testing was set on.
 * @param area an Point which should be hit-tested.
 * @returns an HitTestResult value.
 *
 * @cat listener-callback
 *
 * @sa SetWindowHitTest
 * @sa HitTest
 */
using HitTestCB =
  MakeTrailingCallback<HitTestResult(WindowRaw win, const PointRaw* area)>;

/**
 * Opaque type for an EGL surface.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using EGLSurface = SDL_EGLSurface;

#if SDL_VERSION_ATLEAST(3, 4, 0)

/**
 * Window progress state
 *
 * @since This enum is available since SDL 3.2.8.
 */
using ProgressState = SDL_ProgressState;

/// An invalid progress state indicating an error; check GetError()
constexpr ProgressState PROGRESS_STATE_INVALID = SDL_PROGRESS_STATE_INVALID;

constexpr ProgressState PROGRESS_STATE_NONE =
  SDL_PROGRESS_STATE_NONE; ///< No progress bar is shown.

/// The progress bar is shown in a indeterminate state.
constexpr ProgressState PROGRESS_STATE_INDETERMINATE =
  SDL_PROGRESS_STATE_INDETERMINATE; ///< The progress bar is shown in a
                                    ///< indeterminate state

constexpr ProgressState PROGRESS_STATE_NORMAL =
  SDL_PROGRESS_STATE_NORMAL; ///< The progress bar is shown in a normal state

constexpr ProgressState PROGRESS_STATE_PAUSED =
  SDL_PROGRESS_STATE_PAUSED; ///< The progress bar is shown in a paused state

/**
 * The progress bar is shown in a state indicating the application had an error
 */
constexpr ProgressState PROGRESS_STATE_ERROR = SDL_PROGRESS_STATE_ERROR;

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

/**
 * Base class to Window.
 *
 * @see Window
 */
struct WindowBase : ResourceBaseT<WindowRaw>
{
  using ResourceBaseT::ResourceBaseT;

  /**
   * Destroy a window.
   *
   * Any child windows owned by the window will be recursively destroyed as
   * well.
   *
   * Note that on some platforms, the visible window may not actually be removed
   * from the screen until the SDL event loop is pumped again, even though the
   * Window is no longer valid after this call.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreatePopupWindow
   * @sa CreateWindow
   * @sa CreateWindowWithProperties
   */
  void Destroy();

  /**
   * Get a window from a stored ID.
   *
   * The numeric ID is what WindowEvent references, and is necessary to map
   * these events to specific Window objects.
   *
   * @param id the ID of the window.
   * @returns the window associated with `id` or nullptr if it doesn't exist;
   *          call GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowID
   */
  static WindowRef FromID(WindowID id);

  /**
   * Get the window that currently has an input grab enabled.
   *
   * @returns the window if input is grabbed or nullptr otherwise.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowMouseGrab
   * @sa SetWindowKeyboardGrab
   */
  static WindowRef GetGrabbed();

  /**
   * Get the display associated with a window.
   *
   * @returns the instance ID of the display containing the center of the window
   *          on success.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetDisplayBounds
   * @sa GetDisplays
   */
  Display GetDisplay() const;

  /**
   * Get the pixel density of a window.
   *
   * This is a ratio of pixel size to window size. For example, if the window is
   * 1920x1080 and it has a high density back buffer of 3840x2160 pixels, it
   * would have a pixel density of 2.0.
   *
   * @returns the pixel density or 0.0f on failure; call GetError() for more
   *          information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowDisplayScale
   */
  float GetPixelDensity() const;

  /**
   * Get the content display scale relative to a window's pixel size.
   *
   * This is a combination of the window pixel density and the display content
   * scale, and is the expected scale for displaying content in this window. For
   * example, if a 3840x2160 window had a display scale of 2.0, the user expects
   * the content to take twice as many pixels and be the same physical size as
   * if it were being displayed in a 1920x1080 window with a display scale of
   * 1.0.
   *
   * Conceptually this value corresponds to the scale display setting, and is
   * updated when that setting is changed, or the window moves to a display with
   * a different scale setting.
   *
   * @returns the display scale, or 0.0f on failure; call GetError() for more
   *          information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  float GetDisplayScale() const;

  /**
   * Set the display mode to use when a window is visible and fullscreen.
   *
   * This only affects the display mode used when the window is fullscreen. To
   * change the window size when the window is not fullscreen, use
   * SetWindowSize().
   *
   * If the window is currently in the fullscreen state, this request is
   * asynchronous on some windowing systems and the new mode dimensions may not
   * be applied immediately upon the return of this function. If an immediate
   * change is required, call SyncWindow() to block until the changes have taken
   * effect.
   *
   * When the new mode takes effect, an EVENT_WINDOW_RESIZED and/or an
   * EVENT_WINDOW_PIXEL_SIZE_CHANGED event will be emitted with the new mode
   * dimensions.
   *
   * @param mode a pointer to the display mode to use, which can be nullptr for
   *             borderless fullscreen desktop mode, or one of the fullscreen
   *             modes returned by GetFullscreenDisplayModes() to set an
   *             exclusive fullscreen mode.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowFullscreenMode
   * @sa SetWindowFullscreen
   * @sa SyncWindow
   */
  void SetFullscreenMode(OptionalRef<const DisplayMode> mode);

  /**
   * Query the display mode to use when a window is visible at fullscreen.
   *
   * @returns a pointer to the exclusive fullscreen mode to use or nullptr for
   *          borderless fullscreen desktop mode.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowFullscreenMode
   * @sa SetWindowFullscreen
   */
  const DisplayMode& GetFullscreenMode() const;

  /**
   * Get the raw ICC profile data for the screen the window is currently on.
   *
   * @returns the raw ICC profile data on success.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  OwnPtr<void> GetICCProfile() const;

  /**
   * Get the pixel format associated with the window.
   *
   * @returns the pixel format of the window on success.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  PixelFormat GetPixelFormat() const;

  /**
   * Get the numeric ID of a window.
   *
   * The numeric ID is what WindowEvent references, and is necessary to map
   * these events to specific Window objects.
   *
   * @returns the ID of the window on success.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowFromID
   */
  WindowID GetID() const;

  /**
   * Get parent of a window.
   *
   * @returns the parent of the window on success or nullptr if the window has
   *          no parent.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreatePopupWindow
   */
  WindowRef GetParent() const;

  /**
   * Get the properties associated with a window.
   *
   * The following read-only properties are provided by SDL:
   *
   * - `prop.Window.SHAPE_POINTER`: the surface associated with a shaped window
   * - `prop.Window.HDR_ENABLED_BOOLEAN`: true if the window has HDR headroom
   *   above the SDR white point. This property can change dynamically when
   *   EVENT_WINDOW_HDR_STATE_CHANGED is sent.
   * - `prop.Window.SDR_WHITE_LEVEL_FLOAT`: the value of SDR white in the
   *   COLORSPACE_SRGB_LINEAR colorspace. On Windows this corresponds to the SDR
   *   white level in scRGB colorspace, and on Apple platforms this is always
   *   1.0 for EDR content. This property can change dynamically when
   *   EVENT_WINDOW_HDR_STATE_CHANGED is sent.
   * - `prop.Window.HDR_HEADROOM_FLOAT`: the additional high dynamic range that
   *   can be displayed, in terms of the SDR white point. When HDR is not
   *   enabled, this will be 1.0. This property can change dynamically when
   *   EVENT_WINDOW_HDR_STATE_CHANGED is sent.
   *
   * On Android:
   *
   * - `prop.Window.ANDROID_WINDOW_POINTER`: the ANativeWindow associated with
   *   the window
   * - `prop.Window.ANDROID_SURFACE_POINTER`: the EGLSurface associated with the
   *   window
   *
   * On iOS:
   *
   * - `prop.Window.UIKIT_WINDOW_POINTER`: the `(__unsafe_unretained)` UIWindow
   *   associated with the window
   * - `prop.Window.UIKIT_METAL_VIEW_TAG_NUMBER`: the NSInteger tag associated
   *   with metal views on the window
   * - `prop.Window.UIKIT_OPENGL_FRAMEBUFFER_NUMBER`: the OpenGL view's
   *   framebuffer object. It must be bound when rendering to the screen using
   *   OpenGL.
   * - `prop.Window.UIKIT_OPENGL_RENDERBUFFER_NUMBER`: the OpenGL view's
   *   renderbuffer object. It must be bound when GL_SwapWindow is called.
   * - `prop.Window.UIKIT_OPENGL_RESOLVE_FRAMEBUFFER_NUMBER`: the OpenGL view's
   *   resolve framebuffer, when MSAA is used.
   *
   * On KMS/DRM:
   *
   * - `prop.Window.KMSDRM_DEVICE_INDEX_NUMBER`: the device index associated
   *   with the window (e.g. the X in /dev/dri/cardX)
   * - `prop.Window.KMSDRM_DRM_FD_NUMBER`: the DRM FD associated with the window
   * - `prop.Window.KMSDRM_GBM_DEVICE_POINTER`: the GBM device associated with
   *   the window
   *
   * On macOS:
   *
   * - `prop.Window.COCOA_WINDOW_POINTER`: the `(__unsafe_unretained)` NSWindow
   *   associated with the window
   * - `prop.Window.COCOA_METAL_VIEW_TAG_NUMBER`: the NSInteger tag associated
   *   with metal views on the window
   *
   * On OpenVR:
   *
   * - `prop.Window.OPENVR_OVERLAY_ID_NUMBER`: the OpenVR Overlay Handle ID for
   *   the associated overlay window.
   *
   * On Vivante:
   *
   * - `prop.Window.VIVANTE_DISPLAY_POINTER`: the EGLNativeDisplayType
   *   associated with the window
   * - `prop.Window.VIVANTE_WINDOW_POINTER`: the EGLNativeWindowType associated
   *   with the window
   * - `prop.Window.VIVANTE_SURFACE_POINTER`: the EGLSurface associated with the
   *   window
   *
   * On Windows:
   *
   * - `prop.Window.WIN32_HWND_POINTER`: the HWND associated with the window
   * - `prop.Window.WIN32_HDC_POINTER`: the HDC associated with the window
   * - `prop.Window.WIN32_INSTANCE_POINTER`: the HINSTANCE associated with the
   *   window
   *
   * On Wayland:
   *
   * Note: The `xdg_*` window objects do not internally persist across window
   * show/hide calls. They will be null if the window is hidden and must be
   * queried each time it is shown.
   *
   * - `prop.Window.WAYLAND_DISPLAY_POINTER`: the wl_display associated with the
   *   window
   * - `prop.Window.WAYLAND_SURFACE_POINTER`: the wl_surface associated with the
   *   window
   * - `prop.Window.WAYLAND_VIEWPORT_POINTER`: the wp_viewport associated with
   *   the window
   * - `prop.Window.WAYLAND_EGL_WINDOW_POINTER`: the wl_egl_window associated
   *   with the window
   * - `prop.Window.WAYLAND_XDG_SURFACE_POINTER`: the xdg_surface associated
   *   with the window
   * - `prop.Window.WAYLAND_XDG_TOPLEVEL_POINTER`: the xdg_toplevel role
   *   associated with the window
   * - 'prop.Window.WAYLAND_XDG_TOPLEVEL_EXPORT_HANDLE_STRING': the export
   *   handle associated with the window
   * - `prop.Window.WAYLAND_XDG_POPUP_POINTER`: the xdg_popup role associated
   *   with the window
   * - `prop.Window.WAYLAND_XDG_POSITIONER_POINTER`: the xdg_positioner
   *   associated with the window, in popup mode
   *
   * On X11:
   *
   * - `prop.Window.X11_DISPLAY_POINTER`: the X11 Display associated with the
   *   window
   * - `prop.Window.X11_SCREEN_NUMBER`: the screen number associated with the
   *   window
   * - `prop.Window.X11_WINDOW_NUMBER`: the X11 Window associated with the
   *   window
   *
   * On Emscripten:
   *
   * - `prop.Window.EMSCRIPTEN_CANVAS_ID_STRING`: the id the canvas element will
   *   have
   * - `prop.Window.EMSCRIPTEN_KEYBOARD_ELEMENT_STRING`: the keyboard element
   *   that associates keyboard events to this window
   *
   * @returns a valid property ID on success.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  PropertiesRef GetProperties() const;

  /**
   * Get the window flags.
   *
   * @returns a mask of the WindowFlags associated with `window`.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateWindow
   * @sa HideWindow
   * @sa MaximizeWindow
   * @sa MinimizeWindow
   * @sa SetWindowFullscreen
   * @sa SetWindowMouseGrab
   * @sa SetWindowFillDocument
   * @sa ShowWindow
   */
  WindowFlags GetFlags() const;

  /**
   * Set the title of a window.
   *
   * This string is expected to be in UTF-8 encoding.
   *
   * @param title the desired window title in UTF-8 format.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowTitle
   */
  void SetTitle(StringParam title);

  /**
   * Get the title of a window.
   *
   * @returns the title of the window in UTF-8 format or "" if there is no
   *          title.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowTitle
   */
  const char* GetTitle() const;

  /**
   * Set the icon for a window.
   *
   * If this function is passed a surface with alternate representations added
   * using AddSurfaceAlternateImage(), the surface will be interpreted as the
   * content to be used for 100% display scale, and the alternate
   * representations will be used for high DPI situations. For example, if the
   * original surface is 32x32, then on a 2x macOS display or 200% display scale
   * on Windows, a 64x64 version of the image will be used, if available. If a
   * matching version of the image isn't available, the closest larger size
   * image will be downscaled to the appropriate size and be used instead, if
   * available. Otherwise, the closest smaller image will be upscaled and be
   * used instead.
   *
   * @param icon an Surface structure containing the icon for the window.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa AddSurfaceAlternateImage
   */
  void SetIcon(SurfaceRef icon);

  /**
   * Request that the window's position be set.
   *
   * If the window is in an exclusive fullscreen or maximized state, this
   * request has no effect.
   *
   * This can be used to reposition fullscreen-desktop windows onto a different
   * display, however, as exclusive fullscreen windows are locked to a specific
   * display, they can only be repositioned programmatically via
   * SetWindowFullscreenMode().
   *
   * On some windowing systems this request is asynchronous and the new
   * coordinates may not have have been applied immediately upon the return of
   * this function. If an immediate change is required, call SyncWindow() to
   * block until the changes have taken effect.
   *
   * When the window position changes, an EVENT_WINDOW_MOVED event will be
   * emitted with the window's new coordinates. Note that the new coordinates
   * may not match the exact coordinates requested, as some windowing systems
   * can restrict the position of the window in certain scenarios (e.g.
   * constraining the position so the window is always within desktop bounds).
   * Additionally, as this is just a request, it can be denied by the windowing
   * system.
   *
   * @param p the coordinates of the window, or `WINDOWPOS_CENTERED` or
   *          `WINDOWPOS_UNDEFINED`.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowPosition
   * @sa SyncWindow
   */
  void SetPosition(const PointRaw& p);

  /**
   * Get the position of a window.
   *
   * This is the current position of the window as last reported by the
   * windowing system.
   *
   * If you do not need the value for one of the positions a nullptr may be
   * passed in the `x` or `y` parameter.
   *
   * @param x a pointer filled in with the x position of the window, may be
   *          nullptr.
   * @param y a pointer filled in with the y position of the window, may be
   *          nullptr.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowPosition
   */
  void GetPosition(int* x, int* y) const;

  /**
   * Get the position of a window.
   *
   * This is the current position of the window as last reported by the
   * windowing system.
   *
   * If you do not need the value for one of the positions a nullptr may be
   * passed in the `x` or `y` parameter.
   *
   * @returns the position on success.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowPosition
   */
  Point GetPosition() const;

  /**
   * Request that the size of a window's client area be set.
   *
   * If the window is in a fullscreen or maximized state, this request has no
   * effect.
   *
   * To change the exclusive fullscreen mode of a window, use
   * SetWindowFullscreenMode().
   *
   * On some windowing systems, this request is asynchronous and the new window
   * size may not have have been applied immediately upon the return of this
   * function. If an immediate change is required, call SyncWindow() to block
   * until the changes have taken effect.
   *
   * When the window size changes, an EVENT_WINDOW_RESIZED event will be emitted
   * with the new window dimensions. Note that the new dimensions may not match
   * the exact size requested, as some windowing systems can restrict the window
   * size in certain scenarios (e.g. constraining the size of the content area
   * to remain within the usable desktop bounds). Additionally, as this is just
   * a request, it can be denied by the windowing system.
   *
   * @param size the width and height of the window, must be > 0.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowSize
   * @sa SetWindowFullscreenMode
   * @sa SyncWindow
   */
  void SetSize(const PointRaw& size);

  /**
   * Get the size of a window's client area.
   *
   * The window pixel size may differ from its window coordinate size if the
   * window is on a high pixel density display. Use GetWindowSizeInPixels() or
   * GetRenderOutputSize() to get the real client area size in pixels.
   *
   * @param w a pointer filled in with the width of the window, may be nullptr.
   * @param h a pointer filled in with the height of the window, may be nullptr.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetRenderOutputSize
   * @sa GetWindowSizeInPixels
   * @sa SetWindowSize
   * @sa EVENT_WINDOW_RESIZED
   */
  void GetSize(int* w, int* h) const;

  /**
   * Get the size of a window's client area.
   *
   * The window pixel size may differ from its window coordinate size if the
   * window is on a high pixel density display. Use GetWindowSizeInPixels() or
   * GetRenderOutputSize() to get the real client area size in pixels.
   *
   * @returns a point with width and height on success
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetRenderOutputSize
   * @sa GetWindowSizeInPixels
   * @sa SetWindowSize
   * @sa EVENT_WINDOW_RESIZED
   * @sa GetSize(int *, int *)
   */
  Point GetSize() const;

  /**
   * @brief Request the window's position and size to be set.
   *
   * @param rect the rect containing the new coordinates
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @sa WindowRef.SetPosition()
   * @sa WindowRef.SetSize()
   */
  void SetRect(Rect rect);

  /**
   * Get the position and client size of a window.
   *
   * This is the current position of the window as last reported by the
   * windowing system.
   *
   * The window pixel size may differ from its window coordinate size if the
   * window is on a high pixel density display. Use Window.GetSizeInPixels()
   * or RendererRef.GetOutputSize() to get the real client area size in pixels.
   *
   * @return Rect with the position and size
   * @throws Error on failure.
   */
  Rect GetRect() const;

  /**
   * Get the safe area for this window.
   *
   * Some devices have portions of the screen which are partially obscured or
   * not interactive, possibly due to on-screen controls, curved edges, camera
   * notches, TV overscan, etc. This function provides the area of the window
   * which is safe to have interactable content. You should continue rendering
   * into the rest of the window, but it should not contain visually important
   * or interactable content.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  Rect GetSafeArea() const;

  /**
   * Request that the aspect ratio of a window's client area be set.
   *
   * The aspect ratio is the ratio of width divided by height, e.g. 2560x1600
   * would be 1.6. Larger aspect ratios are wider and smaller aspect ratios are
   * narrower.
   *
   * If, at the time of this request, the window in a fixed-size state, such as
   * maximized or fullscreen, the request will be deferred until the window
   * exits this state and becomes resizable again.
   *
   * On some windowing systems, this request is asynchronous and the new window
   * aspect ratio may not have have been applied immediately upon the return of
   * this function. If an immediate change is required, call SyncWindow() to
   * block until the changes have taken effect.
   *
   * When the window size changes, an EVENT_WINDOW_RESIZED event will be emitted
   * with the new window dimensions. Note that the new dimensions may not match
   * the exact aspect ratio requested, as some windowing systems can restrict
   * the window size in certain scenarios (e.g. constraining the size of the
   * content area to remain within the usable desktop bounds). Additionally, as
   * this is just a request, it can be denied by the windowing system.
   *
   * @param min_aspect the minimum aspect ratio of the window, or 0.0f for no
   *                   limit.
   * @param max_aspect the maximum aspect ratio of the window, or 0.0f for no
   *                   limit.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowAspectRatio
   * @sa SyncWindow
   */
  void SetAspectRatio(float min_aspect, float max_aspect);

  /**
   * Get the aspect ratio of a window's client area.
   *
   * @param min_aspect a pointer filled in with the minimum aspect ratio of the
   *                   window, may be nullptr.
   * @param max_aspect a pointer filled in with the maximum aspect ratio of the
   *                   window, may be nullptr.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowAspectRatio
   */
  void GetAspectRatio(float* min_aspect, float* max_aspect) const;

  /**
   * Get the size of a window's borders (decorations) around the client area.
   *
   * Note: If this function fails (returns false), the size values will be
   * initialized to 0, 0, 0, 0 (if a non-nullptr pointer is provided), as if the
   * window in question was borderless.
   *
   * Note: This function may fail on systems where the window has not yet been
   * decorated by the display server (for example, immediately after calling
   * CreateWindow). It is recommended that you wait at least until the window
   * has been presented and composited, so that the window system has a chance
   * to decorate the window and provide the border dimensions to SDL.
   *
   * This function also returns false if getting the information is not
   * supported.
   *
   * @param top pointer to variable for storing the size of the top border;
   *            nullptr is permitted.
   * @param left pointer to variable for storing the size of the left border;
   *             nullptr is permitted.
   * @param bottom pointer to variable for storing the size of the bottom
   *               border; nullptr is permitted.
   * @param right pointer to variable for storing the size of the right border;
   *              nullptr is permitted.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowSize
   */
  void GetBordersSize(int* top, int* left, int* bottom, int* right) const;

  /**
   * Get the size of a window's client area, in pixels.
   *
   * @param w a pointer to variable for storing the width in pixels, may be
   *          nullptr.
   * @param h a pointer to variable for storing the height in pixels, may be
   *          nullptr.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateWindow
   * @sa GetWindowSize
   */
  void GetSizeInPixels(int* w, int* h) const;

  /**
   * Get the size of a window's client area, in pixels.
   *
   * @returns the size on success or std::nullopt on failure; call GetError()
   * for more information.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateWindow
   * @sa GetWindowSize
   */
  Point GetSizeInPixels() const;

  /**
   * Set the minimum size of a window's client area.
   *
   * @param p the minimum width and heigh of the window, or 0 for no limit.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowMinimumSize
   * @sa SetWindowMaximumSize
   */
  void SetMinimumSize(const PointRaw& p);

  /**
   * Get the minimum size of a window's client area.
   *
   * @param w a pointer filled in with the minimum width of the window, may be
   *          nullptr.
   * @param h a pointer filled in with the minimum height of the window, may be
   *          nullptr.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowMaximumSize
   * @sa SetWindowMinimumSize
   */
  void GetMinimumSize(int* w, int* h) const;

  /**
   * Set the maximum size of a window's client area.
   *
   * @param p the maximum width and height of the window, or 0 for no limit.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowMaximumSize
   * @sa SetWindowMinimumSize
   */
  void SetMaximumSize(const PointRaw& p);

  /**
   * Get the maximum size of a window's client area.
   *
   * @param w a pointer filled in with the maximum width of the window, may be
   *          nullptr.
   * @param h a pointer filled in with the maximum height of the window, may be
   *          nullptr.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowMinimumSize
   * @sa SetWindowMaximumSize
   */
  void GetMaximumSize(int* w, int* h) const;

  /**
   * Set the border state of a window.
   *
   * This will add or remove the window's `WINDOW_BORDERLESS` flag and add or
   * remove the border from the actual window. This is a no-op if the window's
   * border already matches the requested state.
   *
   * You can't change the border state of a fullscreen window.
   *
   * @param bordered false to remove border, true to add border.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowFlags
   */
  void SetBordered(bool bordered);

  /**
   * Set the user-resizable state of a window.
   *
   * This will add or remove the window's `WINDOW_RESIZABLE` flag and
   * allow/disallow user resizing of the window. This is a no-op if the window's
   * resizable state already matches the requested state.
   *
   * You can't change the resizable state of a fullscreen window.
   *
   * @param resizable true to allow resizing, false to disallow.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowFlags
   */
  void SetResizable(bool resizable);

  /**
   * Set the window to always be above the others.
   *
   * This will add or remove the window's `WINDOW_ALWAYS_ON_TOP` flag. This will
   * bring the window to the front and keep the window above the rest.
   *
   * @param on_top true to set the window always on top, false to disable.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowFlags
   */
  void SetAlwaysOnTop(bool on_top);

#if SDL_VERSION_ATLEAST(3, 4, 0)

  /**
   * Set the window to fill the current document space (Emscripten only).
   *
   * This will add or remove the window's `WINDOW_FILL_DOCUMENT` flag.
   *
   * Currently this flag only applies to the Emscripten target.
   *
   * When enabled, the canvas element fills the entire document. Resize events
   * will be generated as the browser window is resized, as that will adjust the
   * canvas size as well. The canvas will cover anything else on the page,
   * including any controls provided by Emscripten in its generated HTML file
   * (in fact, any elements on the page that aren't the canvas will be moved
   * into a hidden `div` element).
   *
   * Often times this is desirable for a browser-based game, but it means
   * several things that we expect of an SDL window on other platforms might not
   * work as expected, such as minimum window sizes and aspect ratios.
   *
   * @param fill true to set the window to fill the document, false to disable.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.4.0.
   *
   * @sa GetWindowFlags
   */
  void SetFillDocument(bool fill);

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

  /**
   * Show a window.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa HideWindow
   * @sa RaiseWindow
   */
  void Show();

  /**
   * Hide a window.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa ShowWindow
   * @sa WINDOW_HIDDEN
   */
  void Hide();

  /**
   * Request that a window be raised above other windows and gain the input
   * focus.
   *
   * The result of this request is subject to desktop window manager policy,
   * particularly if raising the requested window would result in stealing focus
   * from another application. If the window is successfully raised and gains
   * input focus, an EVENT_WINDOW_FOCUS_GAINED event will be emitted, and the
   * window will have the WINDOW_INPUT_FOCUS flag set.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  void Raise();

  /**
   * Request that the window be made as large as possible.
   *
   * Non-resizable windows can't be maximized. The window must have the
   * WINDOW_RESIZABLE flag set, or this will have no effect.
   *
   * On some windowing systems this request is asynchronous and the new window
   * state may not have have been applied immediately upon the return of this
   * function. If an immediate change is required, call SyncWindow() to block
   * until the changes have taken effect.
   *
   * When the window state changes, an EVENT_WINDOW_MAXIMIZED event will be
   * emitted. Note that, as this is just a request, the windowing system can
   * deny the state change.
   *
   * When maximizing a window, whether the constraints set via
   * SetWindowMaximumSize() are honored depends on the policy of the window
   * manager. Win32 and macOS enforce the constraints when maximizing, while X11
   * and Wayland window managers may vary.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa MinimizeWindow
   * @sa RestoreWindow
   * @sa SyncWindow
   */
  void Maximize();

  /**
   * Request that the window be minimized to an iconic representation.
   *
   * If the window is in a fullscreen state, this request has no direct effect.
   * It may alter the state the window is returned to when leaving fullscreen.
   *
   * On some windowing systems this request is asynchronous and the new window
   * state may not have been applied immediately upon the return of this
   * function. If an immediate change is required, call SyncWindow() to block
   * until the changes have taken effect.
   *
   * When the window state changes, an EVENT_WINDOW_MINIMIZED event will be
   * emitted. Note that, as this is just a request, the windowing system can
   * deny the state change.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa MaximizeWindow
   * @sa RestoreWindow
   * @sa SyncWindow
   */
  void Minimize();

  /**
   * Request that the size and position of a minimized or maximized window be
   * restored.
   *
   * If the window is in a fullscreen state, this request has no direct effect.
   * It may alter the state the window is returned to when leaving fullscreen.
   *
   * On some windowing systems this request is asynchronous and the new window
   * state may not have have been applied immediately upon the return of this
   * function. If an immediate change is required, call SyncWindow() to block
   * until the changes have taken effect.
   *
   * When the window state changes, an EVENT_WINDOW_RESTORED event will be
   * emitted. Note that, as this is just a request, the windowing system can
   * deny the state change.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa MaximizeWindow
   * @sa MinimizeWindow
   * @sa SyncWindow
   */
  void Restore();

  /**
   * Request that the window's fullscreen state be changed.
   *
   * By default a window in fullscreen state uses borderless fullscreen desktop
   * mode, but a specific exclusive display mode can be set using
   * SetWindowFullscreenMode().
   *
   * On some windowing systems this request is asynchronous and the new
   * fullscreen state may not have have been applied immediately upon the return
   * of this function. If an immediate change is required, call SyncWindow() to
   * block until the changes have taken effect.
   *
   * When the window state changes, an EVENT_WINDOW_ENTER_FULLSCREEN or
   * EVENT_WINDOW_LEAVE_FULLSCREEN event will be emitted. Note that, as this is
   * just a request, it can be denied by the windowing system.
   *
   * @param fullscreen true for fullscreen mode, false for windowed mode.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowFullscreenMode
   * @sa SetWindowFullscreenMode
   * @sa SyncWindow
   * @sa WINDOW_FULLSCREEN
   */
  void SetFullscreen(bool fullscreen);

  /**
   * Block until any pending window state is finalized.
   *
   * On asynchronous windowing systems, this acts as a synchronization barrier
   * for pending window state. It will attempt to wait until any pending window
   * state has been applied and is guaranteed to return within finite time. Note
   * that for how long it can potentially block depends on the underlying window
   * system, as window state changes may involve somewhat lengthy animations
   * that must complete before the window is in its final requested state.
   *
   * On windowing systems where changes are immediate, this does nothing.
   *
   * @returns true on success or false if the operation timed out before the
   *          window was in the requested state.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowSize
   * @sa SetWindowPosition
   * @sa SetWindowFullscreen
   * @sa MinimizeWindow
   * @sa MaximizeWindow
   * @sa RestoreWindow
   * @sa SDL_HINT_VIDEO_SYNC_WINDOW_OPERATIONS
   */
  bool Sync();

  /**
   * Return whether the window has a surface associated with it.
   *
   * @returns true if there is a surface associated with the window, or false
   *          otherwise.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowSurface
   */
  bool HasSurface() const;

  /**
   * Get the SDL surface associated with the window.
   *
   * A new surface will be created with the optimal format for the window, if
   * necessary. This surface will be freed when the window is destroyed. Do not
   * free this surface.
   *
   * This surface will be invalidated if the window is resized. After resizing a
   * window this function must be called again to return a valid surface.
   *
   * You may not combine this with 3D or the rendering API on this window.
   *
   * This function is affected by `SDL_HINT_FRAMEBUFFER_ACCELERATION`.
   *
   * @returns the surface associated with the window on success.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa DestroyWindowSurface
   * @sa WindowHasSurface
   * @sa UpdateWindowSurface
   * @sa UpdateWindowSurfaceRects
   */
  Surface GetSurface();

  /**
   * Toggle VSync for the window surface.
   *
   * When a window surface is created, vsync defaults to
   * WINDOW_SURFACE_VSYNC_DISABLED.
   *
   * The `vsync` parameter can be 1 to synchronize present with every vertical
   * refresh, 2 to synchronize present with every second vertical refresh, etc.,
   * WINDOW_SURFACE_VSYNC_ADAPTIVE for late swap tearing (adaptive vsync), or
   * WINDOW_SURFACE_VSYNC_DISABLED to disable. Not every value is supported by
   * every driver, so you should check the return value to see whether the
   * requested setting is supported.
   *
   * @param vsync the vertical refresh sync interval.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowSurfaceVSync
   */
  void SetSurfaceVSync(int vsync);

  /**
   * Get VSync for the window surface.
   *
   * @returns the current vertical refresh sync interval. See
   *          SetWindowSurfaceVSync() for the meaning of the value.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowSurfaceVSync
   */
  int GetSurfaceVSync() const;

  /**
   * Copy the window surface to the screen.
   *
   * This is the function you use to reflect any changes to the surface on the
   * screen.
   *
   * This function is equivalent to the SDL 1.2 API SDL_Flip().
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowSurface
   * @sa UpdateWindowSurfaceRects
   */
  void UpdateSurface();

  /**
   * Copy areas of the window surface to the screen.
   *
   * This is the function you use to reflect changes to portions of the surface
   * on the screen.
   *
   * This function is equivalent to the SDL 1.2 API SDL_UpdateRects().
   *
   * Note that this function will update _at least_ the rectangles specified,
   * but this is only intended as an optimization; in practice, this might
   * update more of the screen (or all of the screen!), depending on what method
   * SDL uses to send pixels to the system.
   *
   * @param rects an array of Rect structures representing areas of the surface
   *              to copy, in pixels.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowSurface
   * @sa UpdateWindowSurface
   */
  void UpdateSurfaceRects(SpanRef<const RectRaw> rects);

  /**
   * Destroy the surface associated with the window.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowSurface
   * @sa WindowHasSurface
   */
  void DestroySurface();

  /**
   * Set a window's keyboard grab mode.
   *
   * Keyboard grab enables capture of system keyboard shortcuts like Alt+Tab or
   * the Meta/Super key. Note that not all system keyboard shortcuts can be
   * captured by applications (one example is Ctrl+Alt+Del on Windows).
   *
   * This is primarily intended for specialized applications such as VNC clients
   * or VM frontends. Normal games should not use keyboard grab.
   *
   * When keyboard grab is enabled, SDL will continue to handle Alt+Tab when the
   * window is full-screen to ensure the user is not trapped in your
   * application. If you have a custom keyboard shortcut to exit fullscreen
   * mode, you may suppress this behavior with
   * `SDL_HINT_ALLOW_ALT_TAB_WHILE_GRABBED`.
   *
   * If the caller enables a grab while another window is currently grabbed, the
   * other window loses its grab in favor of the caller's window.
   *
   * @param grabbed this is true to grab keyboard, and false to release.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowKeyboardGrab
   * @sa SetWindowMouseGrab
   */
  void SetKeyboardGrab(bool grabbed);

  /**
   * Set a window's mouse grab mode.
   *
   * Mouse grab confines the mouse cursor to the window.
   *
   * @param grabbed this is true to grab mouse, and false to release.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowMouseRect
   * @sa SetWindowMouseRect
   * @sa SetWindowKeyboardGrab
   */
  void SetMouseGrab(bool grabbed);

  /**
   * Get a window's keyboard grab mode.
   *
   * @returns true if keyboard is grabbed, and false otherwise.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowKeyboardGrab
   */
  bool GetKeyboardGrab() const;

  /**
   * Get a window's mouse grab mode.
   *
   * @returns true if mouse is grabbed, and false otherwise.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowMouseRect
   * @sa SetWindowMouseRect
   * @sa SetWindowMouseGrab
   * @sa SetWindowKeyboardGrab
   */
  bool GetMouseGrab() const;

  /**
   * Confines the cursor to the specified area of a window.
   *
   * Note that this does NOT grab the cursor, it only defines the area a cursor
   * is restricted to when the window has mouse focus.
   *
   * @param rect a rectangle area in window-relative coordinates. If nullptr the
   *             barrier for the specified window will be destroyed.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowMouseRect
   * @sa GetWindowMouseGrab
   * @sa SetWindowMouseGrab
   */
  void SetMouseRect(const RectRaw& rect);

  /**
   * Get the mouse confinement rectangle of a window.
   *
   * @returns a pointer to the mouse confinement rectangle of a window, or
   *          nullptr if there isn't one.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowMouseRect
   * @sa GetWindowMouseGrab
   * @sa SetWindowMouseGrab
   */
  const RectRaw* GetMouseRect() const;

  /**
   * Set the opacity for a window.
   *
   * The parameter `opacity` will be clamped internally between 0.0f
   * (transparent) and 1.0f (opaque).
   *
   * This function also returns false if setting the opacity isn't supported.
   *
   * @param opacity the opacity value (0.0f - transparent, 1.0f - opaque).
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowOpacity
   */
  void SetOpacity(float opacity);

  /**
   * Get the opacity of a window.
   *
   * If transparency isn't supported on this platform, opacity will be returned
   * as 1.0f without error.
   *
   * @returns the opacity, (0.0f - transparent, 1.0f - opaque), or -1.0f on
   *          failure; call GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowOpacity
   */
  float GetOpacity() const;

  /**
   * Set the window as a child of a parent window.
   *
   * If the window is already the child of an existing window, it will be
   * reparented to the new owner. Setting the parent window to nullptr unparents
   * the window and removes child window status.
   *
   * If a parent window is hidden or destroyed, the operation will be
   * recursively applied to child windows. Child windows hidden with the parent
   * that did not have their hidden status explicitly set will be restored when
   * the parent is shown.
   *
   * Attempting to set the parent of a window that is currently in the modal
   * state will fail. Use SetWindowModal() to cancel the modal status before
   * attempting to change the parent.
   *
   * Popup windows cannot change parents and attempts to do so will fail.
   *
   * Setting a parent window that is currently the sibling or descendent of the
   * child window results in undefined behavior.
   *
   * @param parent the new parent window for the child window.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowModal
   */
  void SetParent(WindowRef parent);

  /**
   * Toggle the state of the window as modal.
   *
   * To enable modal status on a window, the window must currently be the child
   * window of a parent, or toggling modal status on will fail.
   *
   * @param modal true to toggle modal status on, false to toggle it off.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowParent
   * @sa WINDOW_MODAL
   */
  void SetModal(bool modal);

  /**
   * Set whether the window may have input focus.
   *
   * @param focusable true to allow input focus, false to not allow input focus.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  void SetFocusable(bool focusable);

  /**
   * Display the system-level window menu.
   *
   * This default window menu is provided by the system and on some platforms
   * provides functionality for setting or changing privileged state on the
   * window, such as moving it between workspaces or displays, or toggling the
   * always-on-top property.
   *
   * On platforms or desktops where this is unsupported, this function does
   * nothing.
   *
   * @param p the x, y coordinates of the menu, relative to the origin
   *          (top-left) of the client area.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  void ShowSystemMenu(const PointRaw& p);

  /**
   * Provide a callback that decides if a window region has special properties.
   *
   * Normally windows are dragged and resized by decorations provided by the
   * system window manager (a title bar, borders, etc), but for some apps, it
   * makes sense to drag them from somewhere else inside the window itself; for
   * example, one might have a borderless window that wants to be draggable from
   * any part, or simulate its own title bar, etc.
   *
   * This function lets the app provide a callback that designates pieces of a
   * given window as special. This callback is run during event processing if we
   * need to tell the OS to treat a region of the window specially; the use of
   * this callback is known as "hit testing."
   *
   * Mouse input may not be delivered to your application if it is within a
   * special area; the OS will often apply that input to moving the window or
   * resizing the window and not deliver it to the application.
   *
   * Specifying nullptr for a callback disables hit-testing. Hit-testing is
   * disabled by default.
   *
   * Platforms that don't support this functionality will return false
   * unconditionally, even if you're attempting to disable hit-testing.
   *
   * Your callback may fire at any time, and its firing does not indicate any
   * specific behavior (for example, on Windows, this certainly might fire when
   * the OS is deciding whether to drag your window, but it fires for lots of
   * other reasons, too, some unrelated to anything you probably care about _and
   * when the mouse isn't actually at the location it is testing_). Since this
   * can fire at any time, you should try to keep your callback efficient,
   * devoid of allocations, etc.
   *
   * @param callback the function to call when doing a hit-test.
   * @param callback_data an app-defined void pointer passed to **callback**.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  void SetHitTest(HitTest callback, void* callback_data);

  /**
   * Provide a callback that decides if a window region has special properties.
   *
   * Normally windows are dragged and resized by decorations provided by the
   * system window manager (a title bar, borders, etc), but for some apps, it
   * makes sense to drag them from somewhere else inside the window itself; for
   * example, one might have a borderless window that wants to be draggable from
   * any part, or simulate its own title bar, etc.
   *
   * This function lets the app provide a callback that designates pieces of a
   * given window as special. This callback is run during event processing if we
   * need to tell the OS to treat a region of the window specially; the use of
   * this callback is known as "hit testing."
   *
   * Mouse input may not be delivered to your application if it is within a
   * special area; the OS will often apply that input to moving the window or
   * resizing the window and not deliver it to the application.
   *
   * Specifying nullptr for a callback disables hit-testing. Hit-testing is
   * disabled by default.
   *
   * Platforms that don't support this functionality will return false
   * unconditionally, even if you're attempting to disable hit-testing.
   *
   * Your callback may fire at any time, and its firing does not indicate any
   * specific behavior (for example, on Windows, this certainly might fire when
   * the OS is deciding whether to drag your window, but it fires for lots of
   * other reasons, too, some unrelated to anything you probably care about _and
   * when the mouse isn't actually at the location it is testing_). Since this
   * can fire at any time, you should try to keep your callback efficient,
   * devoid of allocations, etc.
   *
   * @param callback the function to call when doing a hit-test.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @cat listener-callback
   */
  void SetHitTest(HitTestCB callback);

  /**
   * Set the shape of a transparent window.
   *
   * This sets the alpha channel of a transparent window and any fully
   * transparent areas are also transparent to mouse clicks. If you are using
   * something besides the SDL render API, then you are responsible for drawing
   * the alpha channel of the window to match the shape alpha channel to get
   * consistent cross-platform results.
   *
   * The shape is copied inside this function, so you can free it afterwards. If
   * your shape surface changes, you should call SetWindowShape() again to
   * update the window. This is an expensive operation, so should be done
   * sparingly.
   *
   * The window must have been created with the WINDOW_TRANSPARENT flag.
   *
   * @param shape the surface representing the shape of the window, or nullptr
   *              to remove any current shape.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  void SetShape(SurfaceRef shape);

  /**
   * Request a window to demand attention from the user.
   *
   * @param operation the operation to perform.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  void Flash(FlashOperation operation);

#if SDL_VERSION_ATLEAST(3, 4, 0)

  /**
   * Sets the state of the progress bar for the given window’s taskbar icon.
   *
   * @param state the progress state. `PROGRESS_STATE_NONE` stops displaying the
   *              progress bar.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.4.0.
   */
  void SetProgressState(ProgressState state);

  /**
   * Get the state of the progress bar for the given window’s taskbar icon.
   *
   * @returns the progress state, or `PROGRESS_STATE_INVALID` on failure; call
   *          GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.4.0.
   */
  ProgressState GetProgressState();

  /**
   * Sets the value of the progress bar for the given window’s taskbar icon.
   *
   * @param value the progress value in the range of [0.0f - 1.0f]. If the value
   *              is outside the valid range, it gets clamped.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.4.0.
   */
  void SetProgressValue(float value);

  /**
   * Get the value of the progress bar for the given window’s taskbar icon.
   *
   * @returns the progress value in the range of [0.0f - 1.0f], or -1.0f on
   *          failure; call GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.4.0.
   */
  float GetProgressValue();

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

  /**
   * Create an OpenGL context for an OpenGL window, and make it current.
   *
   * The OpenGL context will be created with the current states set through
   * GL_SetAttribute().
   *
   * The Window specified must have been created with the WINDOW_OPENGL flag, or
   * context creation will fail.
   *
   * Windows users new to OpenGL should note that, for historical reasons, GL
   * functions added after OpenGL version 1.1 are not available by default.
   * Those functions must be loaded at run-time, either with an OpenGL
   * extension-handling library or with GL_GetProcAddress() and its related
   * functions.
   *
   * GLContext is opaque to the application.
   *
   * @returns the OpenGL context associated with `window` or nullptr on failure;
   *          call GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GL_DestroyContext
   * @sa GL_MakeCurrent
   */
  GLContext CreateGLContext();

  /**
   * Set the currently-active OpenGL context.
   *
   * This function makes a GL context "current," in all the ways that term
   * implies in OpenGL.
   *
   * This is a per-thread state that specifies what context future calls into
   * OpenGL will operate on. Beyond context creation work, you must have a
   * current context for the thread before attempting to use OpenGL in any way.
   *
   * The context must have been created with a compatible window.
   *
   * @param context the OpenGL context to associate with the window.
   * @throws Error on failure.
   *
   * @threadsafety It is safe to call this function from any thread (as long as
   *               a unique GL context was created for that thread).
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GL_CreateContext
   */
  void MakeCurrent(GLContext context);

  /**
   * Get the EGL surface associated with the window.
   *
   * This operates on the current GL context for the calling thread.
   *
   * @returns the EGLSurface pointer associated with the window, or nullptr on
   *          failure.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  EGLSurface GetEGLSurface();

  /**
   * Update a window with OpenGL rendering.
   *
   * This is used with double-buffered OpenGL contexts, which are the default.
   *
   * On macOS, make sure you bind 0 to the draw framebuffer before swapping the
   * window, otherwise nothing will happen. If you aren't using
   * glBindFramebuffer(), this is the default and you won't have to do anything
   * extra.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  void GL_Swap();

  /**
   * Start accepting Unicode text input events in a window.
   *
   * This function will enable text input (EVENT_TEXT_INPUT and
   * EVENT_TEXT_EDITING events) in the specified window. Please use this
   * function paired with StopTextInput().
   *
   * Text input events are not received by default.
   *
   * On some platforms using this function shows the screen keyboard and/or
   * activates an IME, which can prevent some key press events from being passed
   * through.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetTextInputArea
   * @sa StartTextInputWithProperties
   * @sa StopTextInput
   * @sa TextInputActive
   */
  void StartTextInput();

  /**
   * Start accepting Unicode text input events in a window, with properties
   * describing the input.
   *
   * This function will enable text input (EVENT_TEXT_INPUT and
   * EVENT_TEXT_EDITING events) in the specified window. Please use this
   * function paired with StopTextInput().
   *
   * Text input events are not received by default.
   *
   * On some platforms using this function shows the screen keyboard and/or
   * activates an IME, which can prevent some key press events from being passed
   * through.
   *
   * These are the supported properties:
   *
   * - `prop.TextInput.TYPE_NUMBER` - an TextInputType value that describes text
   *   being input, defaults to TEXTINPUT_TYPE_TEXT.
   * - `prop.TextInput.CAPITALIZATION_NUMBER` - an Capitalization value that
   *   describes how text should be capitalized, defaults to
   *   CAPITALIZE_SENTENCES for normal text entry, CAPITALIZE_WORDS for
   *   TEXTINPUT_TYPE_TEXT_NAME, and CAPITALIZE_NONE for e-mail addresses,
   *   usernames, and passwords.
   * - `prop.TextInput.AUTOCORRECT_BOOLEAN` - true to enable auto completion and
   *   auto correction, defaults to true.
   * - `prop.TextInput.MULTILINE_BOOLEAN` - true if multiple lines of text are
   *   allowed. This defaults to true if SDL_HINT_RETURN_KEY_HIDES_IME is "0" or
   *   is not set, and defaults to false if SDL_HINT_RETURN_KEY_HIDES_IME is
   *   "1".
   *
   * On Android you can directly specify the input type:
   *
   * - `prop.TextInput.ANDROID_INPUTTYPE_NUMBER` - the text input type to use,
   *   overriding other properties. This is documented at
   *   https://developer.android.com/reference/android/text/InputType
   *
   * @param props the properties to use.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetTextInputArea
   * @sa StartTextInput
   * @sa StopTextInput
   * @sa TextInputActive
   */
  void StartTextInputWithProperties(PropertiesRef props);

  /**
   * Check whether or not Unicode text input events are enabled for a window.
   *
   * @returns true if text input events are enabled else false.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa StartTextInput
   */
  bool IsTextInputActive() const;

  /**
   * Stop receiving any text input events in a window.
   *
   * If StartTextInput() showed the screen keyboard, this function will hide it.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa StartTextInput
   */
  void StopTextInput();

  /**
   * Dismiss the composition window/IME without disabling the subsystem.
   *
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa StartTextInput
   * @sa StopTextInput
   */
  void ClearComposition();

  /**
   * Set the area used to type Unicode text input.
   *
   * Native input methods may place a window with word suggestions near the
   * cursor, without covering the text being entered.
   *
   * @param rect the Rect representing the text input area, in window
   *             coordinates, or nullptr to clear it.
   * @param cursor the offset of the current cursor location relative to
   *               `rect->x`, in window coordinates.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetTextInputArea
   * @sa StartTextInput
   */
  void SetTextInputArea(const RectRaw& rect, int cursor);

  /**
   * Get the area used to type Unicode text input.
   *
   * This returns the values previously set by SetTextInputArea().
   *
   * @param rect a pointer to an Rect filled in with the text input area, may be
   *             nullptr.
   * @param cursor a pointer to the offset of the current cursor location
   *               relative to `rect->x`, may be nullptr.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetTextInputArea
   */
  void GetTextInputArea(RectRaw* rect, int* cursor) const;

  /**
   * Check whether the screen keyboard is shown for given window.
   *
   * @returns true if screen keyboard is shown or false if not.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa HasScreenKeyboardSupport
   */
  bool IsScreenKeyboardShown() const;

  /**
   * Move the mouse cursor to the given position within the window.
   *
   * This function generates a mouse motion event if relative mode is not
   * enabled. If relative mode is enabled, you can force mouse events for the
   * warp by setting the SDL_HINT_MOUSE_RELATIVE_WARP_MOTION hint.
   *
   * Note that this function will appear to succeed, but not actually move the
   * mouse when used over Microsoft Remote Desktop.
   *
   * @param p the x, y coordinates within the window.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa WarpMouse
   */
  void WarpMouse(const FPointRaw& p);

  /**
   * Set relative mouse mode for a window.
   *
   * While the window has focus and relative mouse mode is enabled, the cursor
   * is hidden, the mouse position is constrained to the window, and SDL will
   * report continuous relative mouse motion even if the mouse is at the edge of
   * the window.
   *
   * If you'd like to keep the mouse position fixed while in relative mode you
   * can use SetWindowMouseRect(). If you'd like the cursor to be at a specific
   * location when relative mode ends, you should use WarpMouseInWindow() before
   * disabling relative mode.
   *
   * This function will flush any pending mouse motion for this window.
   *
   * @param enabled true to enable relative mode, false to disable.
   * @throws Error on failure.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GetWindowRelativeMouseMode
   */
  void SetRelativeMouseMode(bool enabled);

  /**
   * Query whether relative mouse mode is enabled for a window.
   *
   * @returns true if relative mode is enabled for a window or false otherwise.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa SetWindowRelativeMouseMode
   */
  bool GetRelativeMouseMode() const;

  /**
   * Get the renderer associated with a window.
   *
   * @returns the rendering context on success.
   * @throws Error on failure.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   */
  RendererRef GetRenderer() const;
};

/**
 * The struct used as an opaque handle to a window.
 *
 * @since This struct is available since SDL 3.2.0.
 *
 * @cat resource
 *
 * @sa CreateWindow
 */
struct Window : WindowBase
{
  using WindowBase::WindowBase;

  /**
   * Constructs from raw Window.
   *
   * @param resource a WindowRaw to be wrapped.
   *
   * This assumes the ownership, call release() if you need to take back.
   */
  constexpr explicit Window(WindowRaw resource) noexcept
    : WindowBase(resource)
  {
  }

  /// Move constructor
  constexpr Window(Window&& other) noexcept
    : Window(other.release())
  {
  }

  /**
   * Create a window with the specified dimensions and flags.
   *
   * The window size is a request and may be different than expected based on
   * the desktop layout and window manager policies. Your application should be
   * prepared to handle a window of any size.
   *
   * `flags` may be any of the following OR'd together:
   *
   * - `WINDOW_FULLSCREEN`: fullscreen window at desktop resolution
   * - `WINDOW_OPENGL`: window usable with an OpenGL context
   * - `WINDOW_HIDDEN`: window is not visible
   * - `WINDOW_BORDERLESS`: no window decoration
   * - `WINDOW_RESIZABLE`: window can be resized
   * - `WINDOW_MINIMIZED`: window is minimized
   * - `WINDOW_MAXIMIZED`: window is maximized
   * - `WINDOW_MOUSE_GRABBED`: window has grabbed mouse focus
   * - `WINDOW_INPUT_FOCUS`: window has input focus
   * - `WINDOW_MOUSE_FOCUS`: window has mouse focus
   * - `WINDOW_EXTERNAL`: window not created by SDL
   * - `WINDOW_MODAL`: window is modal
   * - `WINDOW_HIGH_PIXEL_DENSITY`: window uses high pixel density back buffer
   *   if possible
   * - `WINDOW_MOUSE_CAPTURE`: window has mouse captured (unrelated to
   *   MOUSE_GRABBED)
   * - `WINDOW_ALWAYS_ON_TOP`: window should always be above others
   * - `WINDOW_UTILITY`: window should be treated as a utility window, not
   *   showing in the task bar and window list
   * - `WINDOW_TOOLTIP`: window should be treated as a tooltip and does not get
   *   mouse or keyboard focus, requires a parent window
   * - `WINDOW_POPUP_MENU`: window should be treated as a popup menu, requires a
   *   parent window
   * - `WINDOW_KEYBOARD_GRABBED`: window has grabbed keyboard input
   * - `WINDOW_VULKAN`: window usable with a Vulkan instance
   * - `WINDOW_METAL`: window usable with a Metal instance
   * - `WINDOW_TRANSPARENT`: window with transparent buffer
   * - `WINDOW_NOT_FOCUSABLE`: window should not be focusable
   *
   * The Window will be shown if WINDOW_HIDDEN is not set. If hidden at creation
   * time, ShowWindow() can be used to show it later.
   *
   * On Apple's macOS, you **must** set the NSHighResolutionCapable Info.plist
   * property to YES, otherwise you will not receive a High-DPI OpenGL canvas.
   *
   * The window pixel size may differ from its window coordinate size if the
   * window is on a high pixel density display. Use GetWindowSize() to query the
   * client area's size in window coordinates, and GetWindowSizeInPixels() or
   * GetRenderOutputSize() to query the drawable size in pixels. Note that the
   * drawable size can vary after the window is created and should be queried
   * again if you get an EVENT_WINDOW_PIXEL_SIZE_CHANGED event.
   *
   * If the window is created with any of the WINDOW_OPENGL or WINDOW_VULKAN
   * flags, then the corresponding LoadLibrary function (GL_LoadLibrary or
   * Vulkan_LoadLibrary) is called and the corresponding UnloadLibrary function
   * is called by DestroyWindow().
   *
   * If WINDOW_VULKAN is specified and there isn't a working Vulkan driver,
   * CreateWindow() will fail, because Vulkan_LoadLibrary() will fail.
   *
   * If WINDOW_METAL is specified on an OS that does not support Metal,
   * CreateWindow() will fail.
   *
   * If WINDOW_TRANSPARENT is specified, the window contents are composited with
   * the desktop using premultiplied alpha, so the color channels must already
   * be multiplied by alpha. For example, white at 50% opacity is (128, 128,
   * 128, 128), not (255, 255, 255, 128). With Renderer, clearing to transparent
   * black and drawing with BLENDMODE_BLEND produces premultiplied output, but
   * colors written with BLENDMODE_NONE or used with RenderClear() must be
   * premultiplied by the application.
   *
   * If you intend to use this window with an Renderer, you should use
   * CreateWindowAndRenderer() instead of this function, to avoid window
   * flicker.
   *
   * On non-Apple devices, SDL requires you to either not link to the Vulkan
   * loader or link to a dynamic library version. This limitation may be removed
   * in a future version of SDL.
   *
   * @param title the title of the window, in UTF-8 encoding.
   * @param size the width and height of the window.
   * @param flags 0, or one or more WindowFlags OR'd together.
   * @post the window that was created or nullptr on failure; call GetError()
   *       for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateWindowAndRenderer
   * @sa CreatePopupWindow
   * @sa CreateWindowWithProperties
   * @sa DestroyWindow
   */
  Window(StringParam title, const PointRaw& size, WindowFlags flags = 0);

  /**
   * Create a child popup window of the specified parent window.
   *
   * The window size is a request and may be different than expected based on
   * the desktop layout and window manager policies. Your application should be
   * prepared to handle a window of any size.
   *
   * The flags parameter **must** contain at least one of the following:
   *
   * - `WINDOW_TOOLTIP`: The popup window is a tooltip and will not pass any
   *   input events.
   * - `WINDOW_POPUP_MENU`: The popup window is a popup menu. The topmost popup
   *   menu will implicitly gain the keyboard focus.
   *
   * The following flags are not relevant to popup window creation and will be
   * ignored:
   *
   * - `WINDOW_MINIMIZED`
   * - `WINDOW_MAXIMIZED`
   * - `WINDOW_FULLSCREEN`
   * - `WINDOW_BORDERLESS`
   *
   * The following flags are incompatible with popup window creation and will
   * cause it to fail:
   *
   * - `WINDOW_UTILITY`
   * - `WINDOW_MODAL`
   *
   * The parent parameter **must** be non-null and a valid window. The parent of
   * a popup window can be either a regular, toplevel window, or another popup
   * window.
   *
   * Popup windows cannot be minimized, maximized, made fullscreen, raised,
   * flash, be made a modal window, be the parent of a toplevel window, or grab
   * the mouse and/or keyboard. Attempts to do so will fail.
   *
   * Popup windows implicitly do not have a border/decorations and do not appear
   * on the taskbar/dock or in lists of windows such as alt-tab menus.
   *
   * By default, popup window positions will automatically be constrained to
   * keep the entire window within display bounds. This can be overridden with
   * the `prop.Window.Create.CONSTRAIN_POPUP_BOOLEAN` property.
   *
   * By default, popup menus will automatically grab keyboard focus from the
   * parent when shown. This behavior can be overridden by setting the
   * `WINDOW_NOT_FOCUSABLE` flag, setting the
   * `prop.Window.Create.FOCUSABLE_BOOLEAN` property to false, or toggling it
   * after creation via the `SetWindowFocusable()` function.
   *
   * If a parent window is hidden or destroyed, any child popup windows will be
   * recursively hidden or destroyed as well. Child popup windows not explicitly
   * hidden will be restored when the parent is shown.
   *
   * @param parent the parent of the window, must not be nullptr.
   * @param offset the x, y position of the popup window relative to the origin
   *               of the parent.
   * @param size the width and height of the window.
   * @param flags WINDOW_TOOLTIP or WINDOW_POPUP_MENU, and zero or more
   *              additional WindowFlags OR'd together.
   * @post the window that was created or nullptr on failure; call GetError()
   *       for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateWindow
   * @sa CreateWindowWithProperties
   * @sa DestroyWindow
   * @sa GetWindowParent
   */
  Window(WindowRef parent,
         const PointRaw& offset,
         const PointRaw& size,
         WindowFlags flags = 0);

  /**
   * Create a window with the specified properties.
   *
   * The window size is a request and may be different than expected based on
   * the desktop layout and window manager policies. Your application should be
   * prepared to handle a window of any size.
   *
   * These are the supported properties:
   *
   * - `prop.Window.Create.ALWAYS_ON_TOP_BOOLEAN`: true if the window should be
   *   always on top
   * - `prop.Window.Create.BORDERLESS_BOOLEAN`: true if the window has no window
   *   decoration
   * - `prop.Window.Create.CONSTRAIN_POPUP_BOOLEAN`: true if the "tooltip" and
   *   "menu" window types should be automatically constrained to be entirely
   *   within display bounds (default), false if no constraints on the position
   *   are desired.
   * - `prop.Window.Create.EXTERNAL_GRAPHICS_CONTEXT_BOOLEAN`: true if the
   *   window will be used with an externally managed graphics context.
   * - `prop.Window.Create.FOCUSABLE_BOOLEAN`: true if the window should accept
   *   keyboard input (defaults true)
   * - `prop.Window.Create.FULLSCREEN_BOOLEAN`: true if the window should start
   *   in fullscreen mode at desktop resolution
   * - `prop.Window.Create.HEIGHT_NUMBER`: the height of the window
   * - `prop.Window.Create.HIDDEN_BOOLEAN`: true if the window should start
   *   hidden
   * - `prop.Window.Create.HIGH_PIXEL_DENSITY_BOOLEAN`: true if the window uses
   *   a high pixel density buffer if possible
   * - `prop.Window.Create.MAXIMIZED_BOOLEAN`: true if the window should start
   *   maximized
   * - `prop.Window.Create.MENU_BOOLEAN`: true if the window is a popup menu
   * - `prop.Window.Create.METAL_BOOLEAN`: true if the window will be used with
   *   Metal rendering
   * - `prop.Window.Create.MINIMIZED_BOOLEAN`: true if the window should start
   *   minimized
   * - `prop.Window.Create.MODAL_BOOLEAN`: true if the window is modal to its
   *   parent
   * - `prop.Window.Create.MOUSE_GRABBED_BOOLEAN`: true if the window starts
   *   with grabbed mouse focus
   * - `prop.Window.Create.OPENGL_BOOLEAN`: true if the window will be used with
   *   OpenGL rendering
   * - `prop.Window.Create.PARENT_POINTER`: an Window that will be the parent of
   *   this window, required for windows with the "tooltip", "menu", and "modal"
   *   properties
   * - `prop.Window.Create.RESIZABLE_BOOLEAN`: true if the window should be
   *   resizable
   * - `prop.Window.Create.TITLE_STRING`: the title of the window, in UTF-8
   *   encoding
   * - `prop.Window.Create.TRANSPARENT_BOOLEAN`: true if the window show
   *   transparent in the areas with alpha of 0
   * - `prop.Window.Create.TOOLTIP_BOOLEAN`: true if the window is a tooltip
   * - `prop.Window.Create.UTILITY_BOOLEAN`: true if the window is a utility
   *   window, not showing in the task bar and window list
   * - `prop.Window.Create.VULKAN_BOOLEAN`: true if the window will be used with
   *   Vulkan rendering
   * - `prop.Window.Create.WIDTH_NUMBER`: the width of the window
   * - `prop.Window.Create.X_NUMBER`: the x position of the window, or
   *   `WINDOWPOS_CENTERED`, defaults to `WINDOWPOS_UNDEFINED`. This is relative
   *   to the parent for windows with the "tooltip" or "menu" property set.
   * - `prop.Window.Create.Y_NUMBER`: the y position of the window, or
   *   `WINDOWPOS_CENTERED`, defaults to `WINDOWPOS_UNDEFINED`. This is relative
   *   to the parent for windows with the "tooltip" or "menu" property set.
   *
   * These are additional supported properties on macOS:
   *
   * - `prop.Window.Create.COCOA_WINDOW_POINTER`: the `(__unsafe_unretained)`
   *   NSWindow associated with the window, if you want to wrap an existing
   *   window.
   * - `prop.Window.Create.COCOA_VIEW_POINTER`: the `(__unsafe_unretained)`
   *   NSView associated with the window, defaults to `[window contentView]`
   *
   * These are additional supported properties on iOS, tvOS, and visionOS:
   *
   * - `prop.Window.Create.WINDOWSCENE_POINTER`: the `(__unsafe_unretained)`
   *   UIWindowScene associated with the window, defaults to the active window
   *   scene.
   *
   * These are additional supported properties on Wayland:
   *
   * - `prop.Window.Create.WAYLAND_SURFACE_ROLE_CUSTOM_BOOLEAN` - true if the
   *   application wants to use the Wayland surface for a custom role and does
   *   not want it attached to an XDG toplevel window. See
   *   [README-wayland](README-wayland) for more information on using custom
   *   surfaces.
   * - `prop.Window.Create.WAYLAND_CREATE_EGL_WINDOW_BOOLEAN` - true if the
   *   application wants an associated `wl_egl_window` object to be created and
   *   attached to the window, even if the window does not have the OpenGL
   *   property or `WINDOW_OPENGL` flag set.
   * - `prop.Window.Create.WAYLAND_WL_SURFACE_POINTER` - the wl_surface
   *   associated with the window, if you want to wrap an existing window. See
   *   [README-wayland](README-wayland) for more information.
   *
   * These are additional supported properties on Windows:
   *
   * - `prop.Window.Create.WIN32_HWND_POINTER`: the HWND associated with the
   *   window, if you want to wrap an existing window.
   * - `prop.Window.Create.WIN32_PIXEL_FORMAT_HWND_POINTER`: optional, another
   *   window to share pixel format with, useful for OpenGL windows
   *
   * These are additional supported properties with X11:
   *
   * - `prop.Window.Create.X11_WINDOW_NUMBER`: the X11 Window associated with
   *   the window, if you want to wrap an existing window.
   *
   * The window is implicitly shown if the "hidden" property is not set.
   *
   * These are additional supported properties with Emscripten:
   *
   * - `prop.Window.Create.EMSCRIPTEN_CANVAS_ID_STRING`: the id given to the
   *   canvas element. This should start with a '#' sign
   * - `prop.Window.Create.EMSCRIPTEN_KEYBOARD_ELEMENT_STRING`: override the
   *   binding element for keyboard inputs for this canvas. The variable can be
   *   one of:
   * - "#window": the javascript window object (default)
   * - "#document": the javascript document object
   * - "#screen": the javascript window.screen object
   * - "#canvas": the WebGL canvas element
   * - "#none": Don't bind anything at all
   * - any other string without a leading # sign applies to the element on the
   *   page with that ID. Windows with the "tooltip" and "menu" properties are
   *   popup windows and have the behaviors and guidelines outlined in
   *   CreatePopupWindow().
   *
   * If this window is being created to be used with an Renderer, you should not
   * add a graphics API specific property (`prop.Window.Create.OPENGL_BOOLEAN`,
   * etc), as SDL will handle that internally when it chooses a renderer.
   * However, SDL might need to recreate your window at that point, which may
   * cause the window to appear briefly, and then flicker as it is recreated.
   * The correct approach to this is to create the window with the
   * `prop.Window.Create.HIDDEN_BOOLEAN` property set to true, then create the
   * renderer, then show the window with ShowWindow().
   *
   * @param props the properties to use.
   * @post the window that was created or nullptr on failure; call GetError()
   *       for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa CreateProperties
   * @sa CreateWindow
   * @sa DestroyWindow
   */
  Window(PropertiesRef props);

  /// Destructor
  ~Window() { SDL_DestroyWindow(get()); }

  /// Assignment operator.
  constexpr Window& operator=(Window&& other) noexcept
  {
    swap(*this, other);
    return *this;
  }
};

/**
 * A magic value used with WINDOWPOS_UNDEFINED.
 *
 * Generally this macro isn't used directly, but rather through
 * WINDOWPOS_UNDEFINED or WINDOWPOS_UNDEFINED_DISPLAY.
 *
 * @since This constant is available since SDL 3.2.0.
 *
 * @sa SetWindowPosition
 */
constexpr int WINDOWPOS_UNDEFINED_MASK = SDL_WINDOWPOS_UNDEFINED_MASK;

/**
 * Used to indicate that you don't care what the window position is.
 *
 * If you _really_ don't care, WINDOWPOS_UNDEFINED is the same, but always uses
 * the primary display instead of specifying one.
 *
 * @param X the Display of the display to use.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowPosition
 */
constexpr int WINDOWPOS_UNDEFINED_DISPLAY(int X)
{
  return SDL_WINDOWPOS_UNDEFINED_DISPLAY(X);
}

/**
 * Used to indicate that you don't care what the window position/display is.
 *
 * This always uses the primary display.
 *
 * @since This constant is available since SDL 3.2.0.
 *
 * @sa SetWindowPosition
 */
constexpr int WINDOWPOS_UNDEFINED = SDL_WINDOWPOS_UNDEFINED;

/**
 * A macro to test if the window position is marked as "undefined."
 *
 * @param X the window position value.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowPosition
 */
constexpr bool WINDOWPOS_ISUNDEFINED(int X)
{
  return SDL_WINDOWPOS_ISUNDEFINED(X);
}

/**
 * A magic value used with WINDOWPOS_CENTERED.
 *
 * Generally this macro isn't used directly, but rather through
 * WINDOWPOS_CENTERED or WINDOWPOS_CENTERED_DISPLAY.
 *
 * @since This constant is available since SDL 3.2.0.
 *
 * @sa SetWindowPosition
 */
constexpr int WINDOWPOS_CENTERED_MASK = SDL_WINDOWPOS_CENTERED_MASK;

/**
 * Used to indicate that the window position should be centered.
 *
 * WINDOWPOS_CENTERED is the same, but always uses the primary display instead
 * of specifying one.
 *
 * @param X the Display of the display to use.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowPosition
 */
constexpr int WINDOWPOS_CENTERED_DISPLAY(int X)
{
  return SDL_WINDOWPOS_CENTERED_DISPLAY(X);
}

/**
 * Used to indicate that the window position should be centered.
 *
 * This always uses the primary display.
 *
 * @since This constant is available since SDL 3.2.0.
 *
 * @sa SetWindowPosition
 */
constexpr int WINDOWPOS_CENTERED = SDL_WINDOWPOS_CENTERED;

/**
 * A macro to test if the window position is marked as "centered."
 *
 * @param X the window position value.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowPosition
 */
constexpr bool WINDOWPOS_ISCENTERED(int X)
{
  return SDL_WINDOWPOS_ISCENTERED(X);
}

/**
 * An opaque handle to an OpenGL context.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa GL_CreateContext
 * @sa GL_SetAttribute
 * @sa GL_MakeCurrent
 * @sa GL_DestroyContext
 *
 * @cat resource
 */
struct GLContext : ResourceBaseT<GLContextRaw>
{
  using ResourceBaseT::ResourceBaseT;

  /**
   * Create an OpenGL context for an OpenGL window, and make it current.
   *
   * The OpenGL context will be created with the current states set through
   * GL_SetAttribute().
   *
   * The Window specified must have been created with the WINDOW_OPENGL flag, or
   * context creation will fail.
   *
   * Windows users new to OpenGL should note that, for historical reasons, GL
   * functions added after OpenGL version 1.1 are not available by default.
   * Those functions must be loaded at run-time, either with an OpenGL
   * extension-handling library or with GL_GetProcAddress() and its related
   * functions.
   *
   * GLContext is opaque to the application.
   *
   * @param window the window to associate with the context.
   * @post the OpenGL context associated with `window` or nullptr on failure;
   *       call GetError() for more information.
   *
   * @threadsafety This function should only be called on the main thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GL_DestroyContext
   * @sa GL_MakeCurrent
   */
  GLContext(WindowRef window);

  /// Converts to underlying GLContextRaw.
  constexpr operator GLContextRaw() const noexcept { return get(); }

  /**
   * Delete an OpenGL context.
   *
   * @throws Error on failure.
   *
   * @threadsafety It is safe to call this function from any thread.
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GL_CreateContext
   */
  void Destroy();

  /**
   * Set the currently-active OpenGL context.
   *
   * This function makes a GL context "current," in all the ways that term
   * implies in OpenGL.
   *
   * This is a per-thread state that specifies what context future calls into
   * OpenGL will operate on. Beyond context creation work, you must have a
   * current context for the thread before attempting to use OpenGL in any way.
   *
   * The context must have been created with a compatible window.
   *
   * @param window the window to associate with the context.
   * @throws Error on failure.
   *
   * @threadsafety It is safe to call this function from any thread (as long as
   *               a unique GL context was created for that thread).
   *
   * @since This function is available since SDL 3.2.0.
   *
   * @sa GL_CreateContext
   */
  void MakeCurrent(WindowRef window);
};

/// RAII owning version GLContext.
struct GLContextScoped : GLContext
{
  using GLContext::GLContext;

  constexpr GLContextScoped(const GLContextScoped& other) = delete;

  /// Move constructor
  constexpr GLContextScoped(GLContextScoped&& other) noexcept
    : GLContext(other.release())
  {
  }

  /// Move constructor
  constexpr GLContextScoped(GLContext&& other) noexcept
    : GLContext(std::move(other).release())
  {
  }

  /// Destructor
  ~GLContextScoped() { SDL_GL_DestroyContext(release()); }
};

/**
 * Opaque type for an EGL display.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using EGLDisplay = SDL_EGLDisplay;

/**
 * Opaque type for an EGL config.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using EGLConfig = SDL_EGLConfig;

/**
 * An EGL attribute, used when creating an EGL context.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using EGLAttrib = SDL_EGLAttrib;

/**
 * An EGL integer attribute, used when creating an EGL surface.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using EGLint = SDL_EGLint;

/**
 * EGL platform attribute initialization callback.
 *
 * This is called when SDL is attempting to create an EGL context, to let the
 * app add extra attributes to its eglGetPlatformDisplay() call.
 *
 * The callback should return a pointer to an EGL attribute array terminated
 * with `EGL_NONE`. If this function returns nullptr, the CreateWindow process
 * will fail gracefully.
 *
 * The returned pointer should be allocated with malloc() and will be passed to
 * free().
 *
 * The arrays returned by each callback will be appended to the existing
 * attribute arrays defined by SDL.
 *
 * @param userdata an app-controlled pointer that is passed to the callback.
 * @returns a newly-allocated array of attributes, terminated with `EGL_NONE`.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa EGL_SetAttributeCallbacks
 */
using EGLAttribArrayCallback = EGLAttrib*(SDLCALL*)(void* userdata);

/**
 * EGL surface/context attribute initialization callback types.
 *
 * This is called when SDL is attempting to create an EGL surface, to let the
 * app add extra attributes to its eglCreateWindowSurface() or eglCreateContext
 * calls.
 *
 * For convenience, the EGLDisplay and EGLConfig to use are provided to the
 * callback.
 *
 * The callback should return a pointer to an EGL attribute array terminated
 * with `EGL_NONE`. If this function returns nullptr, the CreateWindow process
 * will fail gracefully.
 *
 * The returned pointer should be allocated with malloc() and will be passed to
 * free().
 *
 * The arrays returned by each callback will be appended to the existing
 * attribute arrays defined by SDL.
 *
 * @param userdata an app-controlled pointer that is passed to the callback.
 * @param display the EGL display to be used.
 * @param config the EGL config to be used.
 * @returns a newly-allocated array of attributes, terminated with `EGL_NONE`.
 *
 * @since This datatype is available since SDL 3.2.0.
 *
 * @sa EGL_SetAttributeCallbacks
 */
using EGLIntArrayCallback = EGLint*(SDLCALL*)(void* userdata,
                                              EGLDisplay display,
                                              EGLConfig config);

/**
 * An enumeration of OpenGL configuration attributes.
 *
 * While you can set most OpenGL attributes normally, the attributes listed
 * above must be known before SDL creates the window that will be used with the
 * OpenGL context. These attributes are set and read with GL_SetAttribute() and
 * GL_GetAttribute().
 *
 * In some cases, these attributes are minimum requests; the GL does not promise
 * to give you exactly what you asked for. It's possible to ask for a 16-bit
 * depth buffer and get a 24-bit one instead, for example, or to ask for no
 * stencil buffer and still have one available. Context creation should fail if
 * the GL can't provide your requested attributes at a minimum, but you should
 * check to see exactly what you got.
 *
 * @since This enum is available since SDL 3.2.0.
 */
using GLAttr = SDL_GLAttr;

/**
 * the minimum number of bits for the red channel of the color buffer; defaults
 * to 8.
 */
constexpr GLAttr GL_RED_SIZE = SDL_GL_RED_SIZE;

/**
 * the minimum number of bits for the green channel of the color buffer;
 * defaults to 8.
 */
constexpr GLAttr GL_GREEN_SIZE = SDL_GL_GREEN_SIZE;

/**
 * the minimum number of bits for the blue channel of the color buffer; defaults
 * to 8.
 */
constexpr GLAttr GL_BLUE_SIZE = SDL_GL_BLUE_SIZE;

/**
 * the minimum number of bits for the alpha channel of the color buffer;
 * defaults to 8.
 */
constexpr GLAttr GL_ALPHA_SIZE = SDL_GL_ALPHA_SIZE;

/// the minimum number of bits for frame buffer size; defaults to 0.
constexpr GLAttr GL_BUFFER_SIZE = SDL_GL_BUFFER_SIZE;

/**
 * whether the output is single or double buffered; defaults to double buffering
 * on.
 */
constexpr GLAttr GL_DOUBLEBUFFER = SDL_GL_DOUBLEBUFFER;

/// the minimum number of bits in the depth buffer; defaults to 16.
constexpr GLAttr GL_DEPTH_SIZE = SDL_GL_DEPTH_SIZE;

/// the minimum number of bits in the stencil buffer; defaults to 0.
constexpr GLAttr GL_STENCIL_SIZE = SDL_GL_STENCIL_SIZE;

/**
 * the minimum number of bits for the red channel of the accumulation buffer;
 * defaults to 0.
 */
constexpr GLAttr GL_ACCUM_RED_SIZE = SDL_GL_ACCUM_RED_SIZE;

/**
 * the minimum number of bits for the green channel of the accumulation buffer;
 * defaults to 0.
 */
constexpr GLAttr GL_ACCUM_GREEN_SIZE = SDL_GL_ACCUM_GREEN_SIZE;

/**
 * the minimum number of bits for the blue channel of the accumulation buffer;
 * defaults to 0.
 */
constexpr GLAttr GL_ACCUM_BLUE_SIZE = SDL_GL_ACCUM_BLUE_SIZE;

/**
 * the minimum number of bits for the alpha channel of the accumulation buffer;
 * defaults to 0.
 */
constexpr GLAttr GL_ACCUM_ALPHA_SIZE = SDL_GL_ACCUM_ALPHA_SIZE;

constexpr GLAttr GL_STEREO =
  SDL_GL_STEREO; ///< whether the output is stereo 3D; defaults to off.

/// the number of buffers used for multisample anti-aliasing; defaults to 0.
constexpr GLAttr GL_MULTISAMPLEBUFFERS = SDL_GL_MULTISAMPLEBUFFERS;

/**
 * the number of samples used around the current pixel used for multisample
 * anti-aliasing.
 */
constexpr GLAttr GL_MULTISAMPLESAMPLES = SDL_GL_MULTISAMPLESAMPLES;

/**
 * set to 1 to require hardware acceleration, set to 0 to force software
 * rendering; defaults to allow either.
 */
constexpr GLAttr GL_ACCELERATED_VISUAL = SDL_GL_ACCELERATED_VISUAL;

constexpr GLAttr GL_RETAINED_BACKING =
  SDL_GL_RETAINED_BACKING; ///< not used (deprecated).

constexpr GLAttr GL_CONTEXT_MAJOR_VERSION =
  SDL_GL_CONTEXT_MAJOR_VERSION; ///< OpenGL context major version.

constexpr GLAttr GL_CONTEXT_MINOR_VERSION =
  SDL_GL_CONTEXT_MINOR_VERSION; ///< OpenGL context minor version.

/**
 * some combination of 0 or more of elements of the GLContextFlag enumeration;
 * defaults to 0.
 */
constexpr GLAttr GL_CONTEXT_FLAGS = SDL_GL_CONTEXT_FLAGS;

/**
 * type of GL context (Core, Compatibility, ES). See GLProfile; default value
 * depends on platform.
 */
constexpr GLAttr GL_CONTEXT_PROFILE_MASK = SDL_GL_CONTEXT_PROFILE_MASK;

constexpr GLAttr GL_SHARE_WITH_CURRENT_CONTEXT =
  SDL_GL_SHARE_WITH_CURRENT_CONTEXT; ///< OpenGL context sharing; defaults to 0.

/**
 * requests sRGB-capable visual if 1. Defaults to -1 ("don't care"). This is a
 * request; GL drivers might not comply!
 */
constexpr GLAttr GL_FRAMEBUFFER_SRGB_CAPABLE = SDL_GL_FRAMEBUFFER_SRGB_CAPABLE;

/**
 * sets context the release behavior. See GLContextReleaseFlag; defaults to
 * FLUSH.
 */
constexpr GLAttr GL_CONTEXT_RELEASE_BEHAVIOR = SDL_GL_CONTEXT_RELEASE_BEHAVIOR;

/**
 * set context reset notification. See GLContextResetNotification; defaults to
 * NO_NOTIFICATION.
 */
constexpr GLAttr GL_CONTEXT_RESET_NOTIFICATION =
  SDL_GL_CONTEXT_RESET_NOTIFICATION;

constexpr GLAttr GL_CONTEXT_NO_ERROR =
  SDL_GL_CONTEXT_NO_ERROR; ///< GL_CONTEXT_NO_ERROR

constexpr GLAttr GL_FLOATBUFFERS = SDL_GL_FLOATBUFFERS; ///< GL_FLOATBUFFERS

constexpr GLAttr GL_EGL_PLATFORM = SDL_GL_EGL_PLATFORM; ///< GL_EGL_PLATFORM

/**
 * Possible values to be set for the GL_CONTEXT_PROFILE_MASK attribute.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using GLProfile = Uint32;

constexpr GLProfile GL_CONTEXT_PROFILE_CORE =
  SDL_GL_CONTEXT_PROFILE_CORE; ///< OpenGL Core Profile context

constexpr GLProfile GL_CONTEXT_PROFILE_COMPATIBILITY =
  SDL_GL_CONTEXT_PROFILE_COMPATIBILITY; ///< OpenGL Compatibility Profile
                                        ///< context

constexpr GLProfile GL_CONTEXT_PROFILE_ES =
  SDL_GL_CONTEXT_PROFILE_ES; ///< GLX_CONTEXT_ES2_PROFILE_BIT_EXT

/**
 * Possible flags to be set for the GL_CONTEXT_FLAGS attribute.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using GLContextFlag = Uint32;

constexpr GLContextFlag GL_CONTEXT_DEBUG_FLAG =
  SDL_GL_CONTEXT_DEBUG_FLAG; ///< DEBUG_FLAG

constexpr GLContextFlag GL_CONTEXT_FORWARD_COMPATIBLE_FLAG =
  SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG; ///< FORWARD_COMPATIBLE_FLAG

constexpr GLContextFlag GL_CONTEXT_ROBUST_ACCESS_FLAG =
  SDL_GL_CONTEXT_ROBUST_ACCESS_FLAG; ///< ROBUST_ACCESS_FLAG

constexpr GLContextFlag GL_CONTEXT_RESET_ISOLATION_FLAG =
  SDL_GL_CONTEXT_RESET_ISOLATION_FLAG; ///< RESET_ISOLATION_FLAG

/**
 * Possible values to be set for the GL_CONTEXT_RELEASE_BEHAVIOR attribute.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using GLContextReleaseFlag = Uint32;

constexpr GLContextReleaseFlag GL_CONTEXT_RELEASE_BEHAVIOR_NONE =
  SDL_GL_CONTEXT_RELEASE_BEHAVIOR_NONE; ///< BEHAVIOR_NONE

constexpr GLContextReleaseFlag GL_CONTEXT_RELEASE_BEHAVIOR_FLUSH =
  SDL_GL_CONTEXT_RELEASE_BEHAVIOR_FLUSH; ///< BEHAVIOR_FLUSH

/**
 * Possible values to be set GL_CONTEXT_RESET_NOTIFICATION attribute.
 *
 * @since This datatype is available since SDL 3.2.0.
 */
using GLContextResetNotification = Uint32;

constexpr GLContextResetNotification GL_CONTEXT_RESET_NO_NOTIFICATION =
  SDL_GL_CONTEXT_RESET_NO_NOTIFICATION; ///< NO_NOTIFICATION

constexpr GLContextResetNotification GL_CONTEXT_RESET_LOSE_CONTEXT =
  SDL_GL_CONTEXT_RESET_LOSE_CONTEXT; ///< LOSE_CONTEXT

/**
 * Get the number of video drivers compiled into SDL.
 *
 * @returns the number of built in video drivers.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetVideoDriver
 */
inline int GetNumVideoDrivers() { return SDL_GetNumVideoDrivers(); }

/**
 * Get the name of a built in video driver.
 *
 * The video drivers are presented in the order in which they are normally
 * checked during initialization.
 *
 * The names of drivers are all simple, low-ASCII identifiers, like "cocoa",
 * "x11" or "windows". These never have Unicode characters, and are not meant to
 * be proper names.
 *
 * @param index the index of a video driver.
 * @returns the name of the video driver with the given **index**, or nullptr if
 *          index is out of bounds.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetNumVideoDrivers
 */
inline const char* GetVideoDriver(int index)
{
  return SDL_GetVideoDriver(index);
}

/**
 * Get the name of the currently initialized video driver.
 *
 * The names of drivers are all simple, low-ASCII identifiers, like "cocoa",
 * "x11" or "windows". These never have Unicode characters, and are not meant to
 * be proper names.
 *
 * @returns the name of the current video driver or nullptr if no driver has
 *          been initialized.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetNumVideoDrivers
 * @sa GetVideoDriver
 */
inline const char* GetCurrentVideoDriver()
{
  return SDL_GetCurrentVideoDriver();
}

/**
 * Get the current system theme.
 *
 * @returns the current system theme, light, dark, or unknown.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline SystemTheme GetSystemTheme() { return SDL_GetSystemTheme(); }

/**
 * Get a list of currently connected displays.
 *
 * @returns a 0 terminated array of display instance IDs or nullptr on failure;
 *          call GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline OwnArray<DisplayID> GetDisplays()
{
  int count = 0;
  auto data = SDL_GetDisplays(&count);
  return OwnArray<DisplayID>{data, size_t(count)};
}

/**
 * Return the primary display.
 *
 * @returns the instance ID of the primary display on success.
 *
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplays
 */
inline Display GetPrimaryDisplay()
{
  return CheckError(SDL_GetPrimaryDisplay());
}

inline Display Display::GetPrimary() { return SDL::GetPrimaryDisplay(); }

/**
 * Get the properties associated with a display.
 *
 * The following read-only properties are provided by SDL:
 *
 * - `prop.Display.HDR_ENABLED_BOOLEAN`: true if the display has HDR headroom
 *   above the SDR white point. This is for informational and diagnostic
 *   purposes only, as not all platforms provide this information at the display
 *   level.
 *
 * On KMS/DRM:
 *
 * - `prop.Display.KMSDRM_PANEL_ORIENTATION_NUMBER`: the "panel orientation"
 *   property for the display in degrees of clockwise rotation. Note that this
 *   is provided only as a hint, and the application is responsible for any
 *   coordinate transformations needed to conform to the requested display
 *   orientation.
 *
 * On Wayland:
 *
 * - `prop.Display.WAYLAND_WL_OUTPUT_POINTER`: the wl_output associated with the
 *   display
 *
 * On Windows:
 *
 * - `prop.Display.WINDOWS_HMONITOR_POINTER`: the monitor handle (HMONITOR)
 *   associated with the display
 *
 * @param displayID the instance ID of the display to query.
 * @returns a valid property ID on success.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline PropertiesRef GetDisplayProperties(DisplayID displayID)
{
  return CheckError(SDL_GetDisplayProperties(displayID));
}

inline PropertiesRef Display::GetProperties() const
{
  return SDL::GetDisplayProperties(m_displayID);
}

/**
 * Properties for Display.
 *
 * @sa Display.GetProperties
 */
namespace prop::Display {

constexpr auto HDR_ENABLED_BOOLEAN =
  SDL_PROP_DISPLAY_HDR_ENABLED_BOOLEAN; ///< Hdr enabled enabled.

constexpr auto KMSDRM_PANEL_ORIENTATION_NUMBER =
  SDL_PROP_DISPLAY_KMSDRM_PANEL_ORIENTATION_NUMBER; ///< Number for kmsdrm panel
                                                    ///< orientation.

#if SDL_VERSION_ATLEAST(3, 4, 0)

constexpr auto WAYLAND_WL_OUTPUT_POINTER =
  SDL_PROP_DISPLAY_WAYLAND_WL_OUTPUT_POINTER; ///< Pointer to wayland wl output.

constexpr auto WINDOWS_HMONITOR_POINTER =
  SDL_PROP_DISPLAY_WINDOWS_HMONITOR_POINTER; ///< Pointer to windows hmonitor.

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

} // namespace prop::Display

/**
 * Get the name of a display in UTF-8 encoding.
 *
 * @param displayID the instance ID of the display to query.
 * @returns the name of a display or nullptr on failure; call GetError() for
 *          more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplays
 */
inline const char* GetDisplayName(DisplayID displayID)
{
  return SDL_GetDisplayName(displayID);
}

inline const char* Display::GetName() const
{
  return SDL::GetDisplayName(m_displayID);
}

/**
 * Get the desktop area represented by a display.
 *
 * The primary display is often located at (0,0), but may be placed at a
 * different location depending on monitor layout.
 *
 * @param displayID the instance ID of the display to query.
 * @returns the Rect structure filled in with the display bounds.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplayUsableBounds
 * @sa GetDisplays
 */
inline Rect GetDisplayBounds(Display displayID)
{
  Rect bounds;
  SDL_GetDisplayBounds(displayID, &bounds);
  return bounds;
}

inline Rect Display::GetBounds() const
{
  return SDL::GetDisplayBounds(m_displayID);
}

/**
 * Get the usable desktop area represented by a display, in screen coordinates.
 *
 * This is the same area as GetDisplayBounds() reports, but with portions
 * reserved by the system removed. For example, on Apple's macOS, this subtracts
 * the area occupied by the menu bar and dock.
 *
 * Setting a window to be fullscreen generally bypasses these unusable areas, so
 * these are good guidelines for the maximum space available to a non-fullscreen
 * window.
 *
 * @param displayID the instance ID of the display to query.
 * @returns the Rect structure filled in with the display bounds.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplayBounds
 * @sa GetDisplays
 */
inline Rect GetDisplayUsableBounds(Display displayID)
{
  Rect bounds;
  SDL_GetDisplayUsableBounds(displayID, &bounds);
  return bounds;
}

inline Rect Display::GetUsableBounds() const
{
  return SDL::GetDisplayUsableBounds(m_displayID);
}

/**
 * Get the orientation of a display when it is unrotated.
 *
 * @param displayID the instance ID of the display to query.
 * @returns the DisplayOrientation enum value of the display, or
 *          `ORIENTATION_UNKNOWN` if it isn't available.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplays
 */
inline DisplayOrientation GetNaturalDisplayOrientation(DisplayID displayID)
{
  return SDL_GetNaturalDisplayOrientation(displayID);
}

inline DisplayOrientation Display::GetNaturalOrientation() const
{
  return SDL::GetNaturalDisplayOrientation(m_displayID);
}

/**
 * Get the orientation of a display.
 *
 * @param displayID the instance ID of the display to query.
 * @returns the DisplayOrientation enum value of the display, or
 *          `ORIENTATION_UNKNOWN` if it isn't available.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplays
 */
inline DisplayOrientation GetCurrentDisplayOrientation(DisplayID displayID)
{
  return SDL_GetCurrentDisplayOrientation(displayID);
}

inline DisplayOrientation Display::GetCurrentOrientation() const
{
  return SDL::GetCurrentDisplayOrientation(m_displayID);
}

/**
 * Get the content scale of a display.
 *
 * The content scale is the expected scale for content based on the DPI settings
 * of the display. For example, a 4K display might have a 2.0 (200%) display
 * scale, which means that the user expects UI elements to be twice as big on
 * this display, to aid in readability.
 *
 * After window creation, GetWindowDisplayScale() should be used to query the
 * content scale factor for individual windows instead of querying the display
 * for a window and calling this function, as the per-window content scale
 * factor may differ from the base value of the display it is on, particularly
 * on high-DPI and/or multi-monitor desktop configurations.
 *
 * @param displayID the instance ID of the display to query.
 * @returns the content scale of the display, or 0.0f on failure; call
 *          GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowDisplayScale
 * @sa GetDisplays
 */
inline float GetDisplayContentScale(DisplayID displayID)
{
  return SDL_GetDisplayContentScale(displayID);
}

inline float Display::GetContentScale() const
{
  return SDL::GetDisplayContentScale(m_displayID);
}

/**
 * Get a list of fullscreen display modes available on a display.
 *
 * The display modes are sorted in this priority:
 *
 * - w -> largest to smallest
 * - h -> largest to smallest
 * - bits per pixel -> more colors to fewer colors
 * - packed pixel layout -> largest to smallest
 * - refresh rate -> highest to lowest
 * - pixel density -> lowest to highest
 *
 * @param displayID the instance ID of the display to query.
 * @returns a nullptr terminated array of display mode pointers or nullptr on
 *          failure; call GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplays
 */
inline OwnArray<DisplayMode*> GetFullscreenDisplayModes(Display displayID)
{
  int count = 0;
  auto data = CheckError(SDL_GetFullscreenDisplayModes(displayID, &count));
  return OwnArray<DisplayMode*>{data, size_t(count)};
}

inline OwnArray<DisplayMode*> Display::GetFullscreenModes() const
{
  return SDL::GetFullscreenDisplayModes(m_displayID);
}

/**
 * Get the closest match to the requested display mode.
 *
 * The available display modes are scanned and `closest` is filled in with the
 * closest mode matching the requested mode and returned. The mode format and
 * refresh rate default to the desktop mode if they are set to 0. The modes are
 * scanned with size being first priority, format being second priority, and
 * finally checking the refresh rate. If all the available modes are too small,
 * then false is returned.
 *
 * @param displayID the instance ID of the display to query.
 * @param size the width and height in pixels of the desired display mode.
 * @param refresh_rate the refresh rate of the desired display mode, or 0.0f for
 *                     the desktop refresh rate.
 * @param include_high_density_modes boolean to include high density modes in
 *                                   the search.
 * @returns the closest display mode equal to or larger than the desired mode.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplays
 * @sa GetFullscreenDisplayModes
 */
inline DisplayMode GetClosestFullscreenDisplayMode(
  Display displayID,
  const PointRaw& size,
  float refresh_rate,
  bool include_high_density_modes)
{
  DisplayMode mode;
  CheckError(SDL_GetClosestFullscreenDisplayMode(displayID,
                                                 size.x,
                                                 size.y,
                                                 refresh_rate,
                                                 include_high_density_modes,
                                                 &mode));
  return mode;
}

inline DisplayMode Display::GetClosestFullscreenMode(
  const PointRaw& size,
  float refresh_rate,
  bool include_high_density_modes) const
{
  return SDL::GetClosestFullscreenDisplayMode(
    m_displayID, size, refresh_rate, include_high_density_modes);
}

/**
 * Get information about the desktop's display mode.
 *
 * There's a difference between this function and GetCurrentDisplayMode() when
 * SDL runs fullscreen and has changed the resolution. In that case this
 * function will return the previous native display mode, and not the current
 * display mode.
 *
 * @param displayID the instance ID of the display to query.
 * @returns a pointer to the desktop display mode or nullptr on failure; call
 *          GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetCurrentDisplayMode
 * @sa GetDisplays
 */
inline const DisplayMode& GetDesktopDisplayMode(DisplayID displayID)
{
  return *SDL_GetDesktopDisplayMode(displayID);
}

inline const DisplayMode& Display::GetDesktopMode() const
{
  return SDL::GetDesktopDisplayMode(m_displayID);
}

/**
 * Get information about the current display mode.
 *
 * There's a difference between this function and GetDesktopDisplayMode() when
 * SDL runs fullscreen and has changed the resolution. In that case this
 * function will return the current display mode, and not the previous native
 * display mode.
 *
 * @param displayID the instance ID of the display to query.
 * @returns a pointer to the desktop display mode or nullptr on failure; call
 *          GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDesktopDisplayMode
 * @sa GetDisplays
 */
inline const DisplayMode& GetCurrentDisplayMode(DisplayID displayID)
{
  return *SDL_GetCurrentDisplayMode(displayID);
}

inline const DisplayMode& Display::GetCurrentMode() const
{
  return SDL::GetCurrentDisplayMode(m_displayID);
}

/**
 * Get the display containing a point.
 *
 * @param point the point to query.
 * @returns the instance ID of the display containing the point or 0 on failure;
 *          call GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplayBounds
 * @sa GetDisplays
 */
inline Display GetDisplayForPoint(const PointRaw& point)
{
  return SDL_GetDisplayForPoint(&point);
}

inline Display Display::GetForPoint(const PointRaw& point)
{
  return SDL::GetDisplayForPoint(point);
}

/**
 * Get the display primarily containing a rect.
 *
 * @param rect the rect to query.
 * @returns the instance ID of the display entirely containing the rect or
 *          closest to the center of the rect on success.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplayBounds
 * @sa GetDisplays
 */
inline Display GetDisplayForRect(const RectRaw& rect)
{
  return CheckError(SDL_GetDisplayForRect(&rect));
}

inline Display Display::GetForRect(const RectRaw& rect)
{
  return SDL::GetDisplayForRect(rect);
}

/**
 * Get the display associated with a window.
 *
 * @param window the window to query.
 * @returns the instance ID of the display containing the center of the window
 *          on success.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetDisplayBounds
 * @sa GetDisplays
 */
inline Display GetDisplayForWindow(WindowRef window)
{
  return CheckError(SDL_GetDisplayForWindow(window));
}

inline Display WindowBase::GetDisplay() const
{
  return SDL::GetDisplayForWindow(get());
}

/**
 * Get the pixel density of a window.
 *
 * This is a ratio of pixel size to window size. For example, if the window is
 * 1920x1080 and it has a high density back buffer of 3840x2160 pixels, it would
 * have a pixel density of 2.0.
 *
 * @param window the window to query.
 * @returns the pixel density or 0.0f on failure; call GetError() for more
 *          information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowDisplayScale
 */
inline float GetWindowPixelDensity(WindowRef window)
{
  return SDL_GetWindowPixelDensity(window);
}

inline float WindowBase::GetPixelDensity() const
{
  return SDL::GetWindowPixelDensity(get());
}

/**
 * Get the content display scale relative to a window's pixel size.
 *
 * This is a combination of the window pixel density and the display content
 * scale, and is the expected scale for displaying content in this window. For
 * example, if a 3840x2160 window had a display scale of 2.0, the user expects
 * the content to take twice as many pixels and be the same physical size as if
 * it were being displayed in a 1920x1080 window with a display scale of 1.0.
 *
 * Conceptually this value corresponds to the scale display setting, and is
 * updated when that setting is changed, or the window moves to a display with a
 * different scale setting.
 *
 * @param window the window to query.
 * @returns the display scale, or 0.0f on failure; call GetError() for more
 *          information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline float GetWindowDisplayScale(WindowRef window)
{
  return SDL_GetWindowDisplayScale(window);
}

inline float WindowBase::GetDisplayScale() const
{
  return SDL::GetWindowDisplayScale(get());
}

/**
 * Set the display mode to use when a window is visible and fullscreen.
 *
 * This only affects the display mode used when the window is fullscreen. To
 * change the window size when the window is not fullscreen, use
 * SetWindowSize().
 *
 * If the window is currently in the fullscreen state, this request is
 * asynchronous on some windowing systems and the new mode dimensions may not be
 * applied immediately upon the return of this function. If an immediate change
 * is required, call SyncWindow() to block until the changes have taken effect.
 *
 * When the new mode takes effect, an EVENT_WINDOW_RESIZED and/or an
 * EVENT_WINDOW_PIXEL_SIZE_CHANGED event will be emitted with the new mode
 * dimensions.
 *
 * @param window the window to affect.
 * @param mode a pointer to the display mode to use, which can be nullptr for
 *             borderless fullscreen desktop mode, or one of the fullscreen
 *             modes returned by GetFullscreenDisplayModes() to set an exclusive
 *             fullscreen mode.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowFullscreenMode
 * @sa SetWindowFullscreen
 * @sa SyncWindow
 */
inline void SetWindowFullscreenMode(WindowRef window,
                                    OptionalRef<const DisplayMode> mode)
{
  CheckError(SDL_SetWindowFullscreenMode(window, mode));
}

inline void WindowBase::SetFullscreenMode(OptionalRef<const DisplayMode> mode)
{
  SDL::SetWindowFullscreenMode(get(), mode);
}

/**
 * Query the display mode to use when a window is visible at fullscreen.
 *
 * @param window the window to query.
 * @returns a pointer to the exclusive fullscreen mode to use or nullptr for
 *          borderless fullscreen desktop mode.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowFullscreenMode
 * @sa SetWindowFullscreen
 */
inline const DisplayMode& GetWindowFullscreenMode(WindowRef window)
{
  return *SDL_GetWindowFullscreenMode(window);
}

inline const DisplayMode& WindowBase::GetFullscreenMode() const
{
  return SDL::GetWindowFullscreenMode(get());
}

/**
 * Get the raw ICC profile data for the screen the window is currently on.
 *
 * @param window the window to query.
 * @returns the raw ICC profile data on success.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline OwnPtr<void> GetWindowICCProfile(WindowRef window)
{
  size_t size;
  return OwnPtr<void>{CheckError(SDL_GetWindowICCProfile(window, &size))};
}

inline OwnPtr<void> WindowBase::GetICCProfile() const
{
  return SDL::GetWindowICCProfile(get());
}

/**
 * Get the pixel format associated with the window.
 *
 * @param window the window to query.
 * @returns the pixel format of the window on success.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline PixelFormat GetWindowPixelFormat(WindowRef window)
{
  return CheckError(SDL_GetWindowPixelFormat(window));
}

inline PixelFormat WindowBase::GetPixelFormat() const
{
  return SDL::GetWindowPixelFormat(get());
}

/**
 * Get a list of valid windows.
 *
 * @returns a nullptr terminated array of Window pointers or nullptr on failure;
 *          call GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline OwnArray<WindowRef> GetWindows()
{
  int count = 0;
  auto data = CheckError(SDL_GetWindows(&count));
  return OwnArray<WindowRef>{reinterpret_cast<WindowRef*>(data), size_t(count)};
}

/**
 * Create a window with the specified dimensions and flags.
 *
 * The window size is a request and may be different than expected based on the
 * desktop layout and window manager policies. Your application should be
 * prepared to handle a window of any size.
 *
 * `flags` may be any of the following OR'd together:
 *
 * - `WINDOW_FULLSCREEN`: fullscreen window at desktop resolution
 * - `WINDOW_OPENGL`: window usable with an OpenGL context
 * - `WINDOW_HIDDEN`: window is not visible
 * - `WINDOW_BORDERLESS`: no window decoration
 * - `WINDOW_RESIZABLE`: window can be resized
 * - `WINDOW_MINIMIZED`: window is minimized
 * - `WINDOW_MAXIMIZED`: window is maximized
 * - `WINDOW_MOUSE_GRABBED`: window has grabbed mouse focus
 * - `WINDOW_INPUT_FOCUS`: window has input focus
 * - `WINDOW_MOUSE_FOCUS`: window has mouse focus
 * - `WINDOW_EXTERNAL`: window not created by SDL
 * - `WINDOW_MODAL`: window is modal
 * - `WINDOW_HIGH_PIXEL_DENSITY`: window uses high pixel density back buffer if
 *   possible
 * - `WINDOW_MOUSE_CAPTURE`: window has mouse captured (unrelated to
 *   MOUSE_GRABBED)
 * - `WINDOW_ALWAYS_ON_TOP`: window should always be above others
 * - `WINDOW_UTILITY`: window should be treated as a utility window, not showing
 *   in the task bar and window list
 * - `WINDOW_TOOLTIP`: window should be treated as a tooltip and does not get
 *   mouse or keyboard focus, requires a parent window
 * - `WINDOW_POPUP_MENU`: window should be treated as a popup menu, requires a
 *   parent window
 * - `WINDOW_KEYBOARD_GRABBED`: window has grabbed keyboard input
 * - `WINDOW_VULKAN`: window usable with a Vulkan instance
 * - `WINDOW_METAL`: window usable with a Metal instance
 * - `WINDOW_TRANSPARENT`: window with transparent buffer
 * - `WINDOW_NOT_FOCUSABLE`: window should not be focusable
 *
 * The Window will be shown if WINDOW_HIDDEN is not set. If hidden at creation
 * time, ShowWindow() can be used to show it later.
 *
 * On Apple's macOS, you **must** set the NSHighResolutionCapable Info.plist
 * property to YES, otherwise you will not receive a High-DPI OpenGL canvas.
 *
 * The window pixel size may differ from its window coordinate size if the
 * window is on a high pixel density display. Use GetWindowSize() to query the
 * client area's size in window coordinates, and GetWindowSizeInPixels() or
 * GetRenderOutputSize() to query the drawable size in pixels. Note that the
 * drawable size can vary after the window is created and should be queried
 * again if you get an EVENT_WINDOW_PIXEL_SIZE_CHANGED event.
 *
 * If the window is created with any of the WINDOW_OPENGL or WINDOW_VULKAN
 * flags, then the corresponding LoadLibrary function (GL_LoadLibrary or
 * Vulkan_LoadLibrary) is called and the corresponding UnloadLibrary function is
 * called by DestroyWindow().
 *
 * If WINDOW_VULKAN is specified and there isn't a working Vulkan driver,
 * CreateWindow() will fail, because Vulkan_LoadLibrary() will fail.
 *
 * If WINDOW_METAL is specified on an OS that does not support Metal,
 * CreateWindow() will fail.
 *
 * If WINDOW_TRANSPARENT is specified, the window contents are composited with
 * the desktop using premultiplied alpha, so the color channels must already be
 * multiplied by alpha. For example, white at 50% opacity is (128, 128, 128,
 * 128), not (255, 255, 255, 128). With Renderer, clearing to transparent black
 * and drawing with BLENDMODE_BLEND produces premultiplied output, but colors
 * written with BLENDMODE_NONE or used with RenderClear() must be premultiplied
 * by the application.
 *
 * If you intend to use this window with an Renderer, you should use
 * CreateWindowAndRenderer() instead of this function, to avoid window flicker.
 *
 * On non-Apple devices, SDL requires you to either not link to the Vulkan
 * loader or link to a dynamic library version. This limitation may be removed
 * in a future version of SDL.
 *
 * @param title the title of the window, in UTF-8 encoding.
 * @param size the width and height of the window.
 * @param flags 0, or one or more WindowFlags OR'd together.
 * @returns the window that was created or nullptr on failure; call GetError()
 *          for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateWindowAndRenderer
 * @sa CreatePopupWindow
 * @sa CreateWindowWithProperties
 * @sa DestroyWindow
 */
inline Window CreateWindow(StringParam title,
                           const PointRaw& size,
                           WindowFlags flags)
{
  return Window(title, size, flags);
}

inline Window::Window(StringParam title,
                      const PointRaw& size,
                      WindowFlags flags)
  : Window(SDL_CreateWindow(title, size.x, size.y, flags))
{
}

inline Window::Window(WindowRef parent,
                      const PointRaw& offset,
                      const PointRaw& size,
                      WindowFlags flags)
  : Window(
      SDL_CreatePopupWindow(parent, offset.x, offset.y, size.x, size.y, flags))
{
}

inline Window::Window(PropertiesRef props)
  : Window(SDL_CreateWindowWithProperties(props))
{
}

/**
 * Create a child popup window of the specified parent window.
 *
 * The window size is a request and may be different than expected based on the
 * desktop layout and window manager policies. Your application should be
 * prepared to handle a window of any size.
 *
 * The flags parameter **must** contain at least one of the following:
 *
 * - `WINDOW_TOOLTIP`: The popup window is a tooltip and will not pass any input
 *   events.
 * - `WINDOW_POPUP_MENU`: The popup window is a popup menu. The topmost popup
 *   menu will implicitly gain the keyboard focus.
 *
 * The following flags are not relevant to popup window creation and will be
 * ignored:
 *
 * - `WINDOW_MINIMIZED`
 * - `WINDOW_MAXIMIZED`
 * - `WINDOW_FULLSCREEN`
 * - `WINDOW_BORDERLESS`
 *
 * The following flags are incompatible with popup window creation and will
 * cause it to fail:
 *
 * - `WINDOW_UTILITY`
 * - `WINDOW_MODAL`
 *
 * The parent parameter **must** be non-null and a valid window. The parent of a
 * popup window can be either a regular, toplevel window, or another popup
 * window.
 *
 * Popup windows cannot be minimized, maximized, made fullscreen, raised, flash,
 * be made a modal window, be the parent of a toplevel window, or grab the mouse
 * and/or keyboard. Attempts to do so will fail.
 *
 * Popup windows implicitly do not have a border/decorations and do not appear
 * on the taskbar/dock or in lists of windows such as alt-tab menus.
 *
 * By default, popup window positions will automatically be constrained to keep
 * the entire window within display bounds. This can be overridden with the
 * `prop.Window.Create.CONSTRAIN_POPUP_BOOLEAN` property.
 *
 * By default, popup menus will automatically grab keyboard focus from the
 * parent when shown. This behavior can be overridden by setting the
 * `WINDOW_NOT_FOCUSABLE` flag, setting the
 * `prop.Window.Create.FOCUSABLE_BOOLEAN` property to false, or toggling it
 * after creation via the `SetWindowFocusable()` function.
 *
 * If a parent window is hidden or destroyed, any child popup windows will be
 * recursively hidden or destroyed as well. Child popup windows not explicitly
 * hidden will be restored when the parent is shown.
 *
 * @param parent the parent of the window, must not be nullptr.
 * @param offset the x, y position of the popup window relative to the origin
 *               of the parent.
 * @param size the width and height of the window.
 * @param flags WINDOW_TOOLTIP or WINDOW_POPUP_MENU, and zero or more additional
 *              WindowFlags OR'd together.
 * @returns the window that was created or nullptr on failure; call GetError()
 *          for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateWindow
 * @sa CreateWindowWithProperties
 * @sa DestroyWindow
 * @sa GetWindowParent
 */
inline Window CreatePopupWindow(WindowRef parent,
                                const PointRaw& offset,
                                const PointRaw& size,
                                WindowFlags flags)
{
  return Window(parent, offset, size, flags);
}

/**
 * Create a window with the specified properties.
 *
 * The window size is a request and may be different than expected based on the
 * desktop layout and window manager policies. Your application should be
 * prepared to handle a window of any size.
 *
 * These are the supported properties:
 *
 * - `prop.Window.Create.ALWAYS_ON_TOP_BOOLEAN`: true if the window should be
 *   always on top
 * - `prop.Window.Create.BORDERLESS_BOOLEAN`: true if the window has no window
 *   decoration
 * - `prop.Window.Create.CONSTRAIN_POPUP_BOOLEAN`: true if the "tooltip" and
 *   "menu" window types should be automatically constrained to be entirely
 *   within display bounds (default), false if no constraints on the position
 *   are desired.
 * - `prop.Window.Create.EXTERNAL_GRAPHICS_CONTEXT_BOOLEAN`: true if the window
 *   will be used with an externally managed graphics context.
 * - `prop.Window.Create.FOCUSABLE_BOOLEAN`: true if the window should accept
 *   keyboard input (defaults true)
 * - `prop.Window.Create.FULLSCREEN_BOOLEAN`: true if the window should start in
 *   fullscreen mode at desktop resolution
 * - `prop.Window.Create.HEIGHT_NUMBER`: the height of the window
 * - `prop.Window.Create.HIDDEN_BOOLEAN`: true if the window should start hidden
 * - `prop.Window.Create.HIGH_PIXEL_DENSITY_BOOLEAN`: true if the window uses a
 *   high pixel density buffer if possible
 * - `prop.Window.Create.MAXIMIZED_BOOLEAN`: true if the window should start
 *   maximized
 * - `prop.Window.Create.MENU_BOOLEAN`: true if the window is a popup menu
 * - `prop.Window.Create.METAL_BOOLEAN`: true if the window will be used with
 *   Metal rendering
 * - `prop.Window.Create.MINIMIZED_BOOLEAN`: true if the window should start
 *   minimized
 * - `prop.Window.Create.MODAL_BOOLEAN`: true if the window is modal to its
 *   parent
 * - `prop.Window.Create.MOUSE_GRABBED_BOOLEAN`: true if the window starts with
 *   grabbed mouse focus
 * - `prop.Window.Create.OPENGL_BOOLEAN`: true if the window will be used with
 *   OpenGL rendering
 * - `prop.Window.Create.PARENT_POINTER`: an Window that will be the parent of
 *   this window, required for windows with the "tooltip", "menu", and "modal"
 *   properties
 * - `prop.Window.Create.RESIZABLE_BOOLEAN`: true if the window should be
 *   resizable
 * - `prop.Window.Create.TITLE_STRING`: the title of the window, in UTF-8
 *   encoding
 * - `prop.Window.Create.TRANSPARENT_BOOLEAN`: true if the window show
 *   transparent in the areas with alpha of 0
 * - `prop.Window.Create.TOOLTIP_BOOLEAN`: true if the window is a tooltip
 * - `prop.Window.Create.UTILITY_BOOLEAN`: true if the window is a utility
 *   window, not showing in the task bar and window list
 * - `prop.Window.Create.VULKAN_BOOLEAN`: true if the window will be used with
 *   Vulkan rendering
 * - `prop.Window.Create.WIDTH_NUMBER`: the width of the window
 * - `prop.Window.Create.X_NUMBER`: the x position of the window, or
 *   `WINDOWPOS_CENTERED`, defaults to `WINDOWPOS_UNDEFINED`. This is relative
 *   to the parent for windows with the "tooltip" or "menu" property set.
 * - `prop.Window.Create.Y_NUMBER`: the y position of the window, or
 *   `WINDOWPOS_CENTERED`, defaults to `WINDOWPOS_UNDEFINED`. This is relative
 *   to the parent for windows with the "tooltip" or "menu" property set.
 *
 * These are additional supported properties on macOS:
 *
 * - `prop.Window.Create.COCOA_WINDOW_POINTER`: the `(__unsafe_unretained)`
 *   NSWindow associated with the window, if you want to wrap an existing
 *   window.
 * - `prop.Window.Create.COCOA_VIEW_POINTER`: the `(__unsafe_unretained)` NSView
 *   associated with the window, defaults to `[window contentView]`
 *
 * These are additional supported properties on iOS, tvOS, and visionOS:
 *
 * - `prop.Window.Create.WINDOWSCENE_POINTER`: the `(__unsafe_unretained)`
 *   UIWindowScene associated with the window, defaults to the active window
 *   scene.
 *
 * These are additional supported properties on Wayland:
 *
 * - `prop.Window.Create.WAYLAND_SURFACE_ROLE_CUSTOM_BOOLEAN` - true if the
 *   application wants to use the Wayland surface for a custom role and does not
 *   want it attached to an XDG toplevel window. See
 *   [README-wayland](README-wayland) for more information on using custom
 *   surfaces.
 * - `prop.Window.Create.WAYLAND_CREATE_EGL_WINDOW_BOOLEAN` - true if the
 *   application wants an associated `wl_egl_window` object to be created and
 *   attached to the window, even if the window does not have the OpenGL
 *   property or `WINDOW_OPENGL` flag set.
 * - `prop.Window.Create.WAYLAND_WL_SURFACE_POINTER` - the wl_surface associated
 *   with the window, if you want to wrap an existing window. See
 *   [README-wayland](README-wayland) for more information.
 *
 * These are additional supported properties on Windows:
 *
 * - `prop.Window.Create.WIN32_HWND_POINTER`: the HWND associated with the
 *   window, if you want to wrap an existing window.
 * - `prop.Window.Create.WIN32_PIXEL_FORMAT_HWND_POINTER`: optional, another
 *   window to share pixel format with, useful for OpenGL windows
 *
 * These are additional supported properties with X11:
 *
 * - `prop.Window.Create.X11_WINDOW_NUMBER`: the X11 Window associated with the
 *   window, if you want to wrap an existing window.
 *
 * The window is implicitly shown if the "hidden" property is not set.
 *
 * These are additional supported properties with Emscripten:
 *
 * - `prop.Window.Create.EMSCRIPTEN_CANVAS_ID_STRING`: the id given to the
 *   canvas element. This should start with a '#' sign
 * - `prop.Window.Create.EMSCRIPTEN_KEYBOARD_ELEMENT_STRING`: override the
 *   binding element for keyboard inputs for this canvas. The variable can be
 *   one of:
 * - "#window": the javascript window object (default)
 * - "#document": the javascript document object
 * - "#screen": the javascript window.screen object
 * - "#canvas": the WebGL canvas element
 * - "#none": Don't bind anything at all
 * - any other string without a leading # sign applies to the element on the
 *   page with that ID. Windows with the "tooltip" and "menu" properties are
 *   popup windows and have the behaviors and guidelines outlined in
 *   CreatePopupWindow().
 *
 * If this window is being created to be used with an Renderer, you should not
 * add a graphics API specific property (`prop.Window.Create.OPENGL_BOOLEAN`,
 * etc), as SDL will handle that internally when it chooses a renderer. However,
 * SDL might need to recreate your window at that point, which may cause the
 * window to appear briefly, and then flicker as it is recreated. The correct
 * approach to this is to create the window with the
 * `prop.Window.Create.HIDDEN_BOOLEAN` property set to true, then create the
 * renderer, then show the window with ShowWindow().
 *
 * @param props the properties to use.
 * @returns the window that was created or nullptr on failure; call GetError()
 *          for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateProperties
 * @sa CreateWindow
 * @sa DestroyWindow
 */
inline Window CreateWindowWithProperties(PropertiesRef props)
{
  return Window(props);
}

/**
 * Properties for Window creation.
 *
 * @sa CreateWindowWithProperties
 */
namespace prop::Window::Create {

constexpr auto ALWAYS_ON_TOP_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_ALWAYS_ON_TOP_BOOLEAN; ///< Enable always on top.

constexpr auto BORDERLESS_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN; ///< Enable borderless.

#if SDL_VERSION_ATLEAST(3, 2, 18)

constexpr auto CONSTRAIN_POPUP_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_CONSTRAIN_POPUP_BOOLEAN; ///< Enable constrain popup.

#endif // SDL_VERSION_ATLEAST(3, 2, 18)

constexpr auto FOCUSABLE_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_FOCUSABLE_BOOLEAN; ///< Enable focusable.

constexpr auto EXTERNAL_GRAPHICS_CONTEXT_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_EXTERNAL_GRAPHICS_CONTEXT_BOOLEAN; ///< Enable external
                                                            ///< graphics
                                                            ///< context.

constexpr auto FLAGS_NUMBER =
  SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER; ///< Number for flags.

constexpr auto FULLSCREEN_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_FULLSCREEN_BOOLEAN; ///< Enable fullscreen.

constexpr auto HEIGHT_NUMBER =
  SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER; ///< Number for height.

constexpr auto HIDDEN_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_HIDDEN_BOOLEAN; ///< Enable hidden.

constexpr auto HIGH_PIXEL_DENSITY_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_HIGH_PIXEL_DENSITY_BOOLEAN; ///< Enable high pixel
                                                     ///< density.

constexpr auto MAXIMIZED_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_MAXIMIZED_BOOLEAN; ///< Enable maximized.

constexpr auto MENU_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_MENU_BOOLEAN; ///< Enable menu.

constexpr auto METAL_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_METAL_BOOLEAN; ///< Enable metal.

constexpr auto MINIMIZED_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_MINIMIZED_BOOLEAN; ///< Enable minimized.

constexpr auto MODAL_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_MODAL_BOOLEAN; ///< Enable modal.

constexpr auto MOUSE_GRABBED_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_MOUSE_GRABBED_BOOLEAN; ///< Enable mouse grabbed.

constexpr auto OPENGL_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_OPENGL_BOOLEAN; ///< Enable opengl.

constexpr auto PARENT_POINTER =
  SDL_PROP_WINDOW_CREATE_PARENT_POINTER; ///< Pointer to parent.

constexpr auto RESIZABLE_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN; ///< Enable resizable.

constexpr auto TITLE_STRING =
  SDL_PROP_WINDOW_CREATE_TITLE_STRING; ///< String for title.

constexpr auto TRANSPARENT_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_TRANSPARENT_BOOLEAN; ///< Enable transparent.

constexpr auto TOOLTIP_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_TOOLTIP_BOOLEAN; ///< Enable tooltip.

constexpr auto UTILITY_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_UTILITY_BOOLEAN; ///< Enable utility.

constexpr auto VULKAN_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_VULKAN_BOOLEAN; ///< Enable vulkan.

constexpr auto WIDTH_NUMBER =
  SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER; ///< Number for width.

constexpr auto X_NUMBER = SDL_PROP_WINDOW_CREATE_X_NUMBER; ///< Number for x.

constexpr auto Y_NUMBER = SDL_PROP_WINDOW_CREATE_Y_NUMBER; ///< Number for y.

constexpr auto COCOA_WINDOW_POINTER =
  SDL_PROP_WINDOW_CREATE_COCOA_WINDOW_POINTER; ///< Pointer to cocoa window.

constexpr auto COCOA_VIEW_POINTER =
  SDL_PROP_WINDOW_CREATE_COCOA_VIEW_POINTER; ///< Pointer to cocoa view.

#if SDL_VERSION_ATLEAST(3, 4, 0)

constexpr auto WINDOWSCENE_POINTER =
  SDL_PROP_WINDOW_CREATE_WINDOWSCENE_POINTER; ///< Pointer to windowscene.

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

constexpr auto WAYLAND_SURFACE_ROLE_CUSTOM_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_WAYLAND_SURFACE_ROLE_CUSTOM_BOOLEAN; ///< Enable
                                                              ///< wayland
                                                              ///< surface role
                                                              ///< custom.

constexpr auto WAYLAND_CREATE_EGL_WINDOW_BOOLEAN =
  SDL_PROP_WINDOW_CREATE_WAYLAND_CREATE_EGL_WINDOW_BOOLEAN; ///< Enable wayland
                                                            ///< create egl
                                                            ///< window.

constexpr auto WAYLAND_WL_SURFACE_POINTER =
  SDL_PROP_WINDOW_CREATE_WAYLAND_WL_SURFACE_POINTER; ///< Pointer to wayland wl
                                                     ///< surface.

constexpr auto WIN32_HWND_POINTER =
  SDL_PROP_WINDOW_CREATE_WIN32_HWND_POINTER; ///< Pointer to win32 hwnd.

constexpr auto WIN32_PIXEL_FORMAT_HWND_POINTER =
  SDL_PROP_WINDOW_CREATE_WIN32_PIXEL_FORMAT_HWND_POINTER; ///< Pointer to win32
                                                          ///< pixel format
                                                          ///< hwnd.

constexpr auto X11_WINDOW_NUMBER =
  SDL_PROP_WINDOW_CREATE_X11_WINDOW_NUMBER; ///< Number for x11 window.

#if SDL_VERSION_ATLEAST(3, 4, 0)

constexpr auto EMSCRIPTEN_CANVAS_ID_STRING =
  SDL_PROP_WINDOW_CREATE_EMSCRIPTEN_CANVAS_ID_STRING; ///< String for emscripten
                                                      ///< canvas id.

constexpr auto EMSCRIPTEN_KEYBOARD_ELEMENT_STRING =
  SDL_PROP_WINDOW_CREATE_EMSCRIPTEN_KEYBOARD_ELEMENT_STRING; ///< String for
                                                             ///< emscripten
                                                             ///< keyboard
                                                             ///< element.

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

} // namespace prop::Window::Create

/**
 * Get the numeric ID of a window.
 *
 * The numeric ID is what WindowEvent references, and is necessary to map these
 * events to specific Window objects.
 *
 * @param window the window to query.
 * @returns the ID of the window on success.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowFromID
 */
inline WindowID GetWindowID(WindowRef window)
{
  return CheckError(SDL_GetWindowID(window));
}

inline WindowID WindowBase::GetID() const { return SDL::GetWindowID(get()); }

/**
 * Get a window from a stored ID.
 *
 * The numeric ID is what WindowEvent references, and is necessary to map these
 * events to specific Window objects.
 *
 * @param id the ID of the window.
 * @returns the window associated with `id` or nullptr if it doesn't exist; call
 *          GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowID
 */
inline WindowRef GetWindowFromID(WindowID id)
{
  return SDL_GetWindowFromID(id);
}

inline WindowRef WindowBase::FromID(WindowID id)
{
  return SDL::GetWindowFromID(id);
}

/**
 * Get parent of a window.
 *
 * @param window the window to query.
 * @returns the parent of the window on success or nullptr if the window has no
 *          parent.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreatePopupWindow
 */
inline WindowRef GetWindowParent(WindowRef window)
{
  return SDL_GetWindowParent(window);
}

inline WindowRef WindowBase::GetParent() const
{
  return SDL::GetWindowParent(get());
}

/**
 * Get the properties associated with a window.
 *
 * The following read-only properties are provided by SDL:
 *
 * - `prop.Window.SHAPE_POINTER`: the surface associated with a shaped window
 * - `prop.Window.HDR_ENABLED_BOOLEAN`: true if the window has HDR headroom
 *   above the SDR white point. This property can change dynamically when
 *   EVENT_WINDOW_HDR_STATE_CHANGED is sent.
 * - `prop.Window.SDR_WHITE_LEVEL_FLOAT`: the value of SDR white in the
 *   COLORSPACE_SRGB_LINEAR colorspace. On Windows this corresponds to the SDR
 *   white level in scRGB colorspace, and on Apple platforms this is always 1.0
 *   for EDR content. This property can change dynamically when
 *   EVENT_WINDOW_HDR_STATE_CHANGED is sent.
 * - `prop.Window.HDR_HEADROOM_FLOAT`: the additional high dynamic range that
 *   can be displayed, in terms of the SDR white point. When HDR is not enabled,
 *   this will be 1.0. This property can change dynamically when
 *   EVENT_WINDOW_HDR_STATE_CHANGED is sent.
 *
 * On Android:
 *
 * - `prop.Window.ANDROID_WINDOW_POINTER`: the ANativeWindow associated with the
 *   window
 * - `prop.Window.ANDROID_SURFACE_POINTER`: the EGLSurface associated with the
 *   window
 *
 * On iOS:
 *
 * - `prop.Window.UIKIT_WINDOW_POINTER`: the `(__unsafe_unretained)` UIWindow
 *   associated with the window
 * - `prop.Window.UIKIT_METAL_VIEW_TAG_NUMBER`: the NSInteger tag associated
 *   with metal views on the window
 * - `prop.Window.UIKIT_OPENGL_FRAMEBUFFER_NUMBER`: the OpenGL view's
 *   framebuffer object. It must be bound when rendering to the screen using
 *   OpenGL.
 * - `prop.Window.UIKIT_OPENGL_RENDERBUFFER_NUMBER`: the OpenGL view's
 *   renderbuffer object. It must be bound when GL_SwapWindow is called.
 * - `prop.Window.UIKIT_OPENGL_RESOLVE_FRAMEBUFFER_NUMBER`: the OpenGL view's
 *   resolve framebuffer, when MSAA is used.
 *
 * On KMS/DRM:
 *
 * - `prop.Window.KMSDRM_DEVICE_INDEX_NUMBER`: the device index associated with
 *   the window (e.g. the X in /dev/dri/cardX)
 * - `prop.Window.KMSDRM_DRM_FD_NUMBER`: the DRM FD associated with the window
 * - `prop.Window.KMSDRM_GBM_DEVICE_POINTER`: the GBM device associated with the
 *   window
 *
 * On macOS:
 *
 * - `prop.Window.COCOA_WINDOW_POINTER`: the `(__unsafe_unretained)` NSWindow
 *   associated with the window
 * - `prop.Window.COCOA_METAL_VIEW_TAG_NUMBER`: the NSInteger tag associated
 *   with metal views on the window
 *
 * On OpenVR:
 *
 * - `prop.Window.OPENVR_OVERLAY_ID_NUMBER`: the OpenVR Overlay Handle ID for
 *   the associated overlay window.
 *
 * On Vivante:
 *
 * - `prop.Window.VIVANTE_DISPLAY_POINTER`: the EGLNativeDisplayType associated
 *   with the window
 * - `prop.Window.VIVANTE_WINDOW_POINTER`: the EGLNativeWindowType associated
 *   with the window
 * - `prop.Window.VIVANTE_SURFACE_POINTER`: the EGLSurface associated with the
 *   window
 *
 * On Windows:
 *
 * - `prop.Window.WIN32_HWND_POINTER`: the HWND associated with the window
 * - `prop.Window.WIN32_HDC_POINTER`: the HDC associated with the window
 * - `prop.Window.WIN32_INSTANCE_POINTER`: the HINSTANCE associated with the
 *   window
 *
 * On Wayland:
 *
 * Note: The `xdg_*` window objects do not internally persist across window
 * show/hide calls. They will be null if the window is hidden and must be
 * queried each time it is shown.
 *
 * - `prop.Window.WAYLAND_DISPLAY_POINTER`: the wl_display associated with the
 *   window
 * - `prop.Window.WAYLAND_SURFACE_POINTER`: the wl_surface associated with the
 *   window
 * - `prop.Window.WAYLAND_VIEWPORT_POINTER`: the wp_viewport associated with the
 *   window
 * - `prop.Window.WAYLAND_EGL_WINDOW_POINTER`: the wl_egl_window associated with
 *   the window
 * - `prop.Window.WAYLAND_XDG_SURFACE_POINTER`: the xdg_surface associated with
 *   the window
 * - `prop.Window.WAYLAND_XDG_TOPLEVEL_POINTER`: the xdg_toplevel role
 *   associated with the window
 * - 'prop.Window.WAYLAND_XDG_TOPLEVEL_EXPORT_HANDLE_STRING': the export handle
 *   associated with the window
 * - `prop.Window.WAYLAND_XDG_POPUP_POINTER`: the xdg_popup role associated with
 *   the window
 * - `prop.Window.WAYLAND_XDG_POSITIONER_POINTER`: the xdg_positioner associated
 *   with the window, in popup mode
 *
 * On X11:
 *
 * - `prop.Window.X11_DISPLAY_POINTER`: the X11 Display associated with the
 *   window
 * - `prop.Window.X11_SCREEN_NUMBER`: the screen number associated with the
 *   window
 * - `prop.Window.X11_WINDOW_NUMBER`: the X11 Window associated with the window
 *
 * On Emscripten:
 *
 * - `prop.Window.EMSCRIPTEN_CANVAS_ID_STRING`: the id the canvas element will
 *   have
 * - `prop.Window.EMSCRIPTEN_KEYBOARD_ELEMENT_STRING`: the keyboard element that
 *   associates keyboard events to this window
 *
 * @param window the window to query.
 * @returns a valid property ID on success.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline PropertiesRef GetWindowProperties(WindowRef window)
{
  return CheckError(SDL_GetWindowProperties(window));
}

inline PropertiesRef WindowBase::GetProperties() const
{
  return SDL::GetWindowProperties(get());
}

/**
 * Properties for Window
 *
 * Properties within `Create` sub=namespace can be used in
 * CreateWindowWithProperties() to specify window creation parameters. can be
 * used to query information about an existing Window with
 * Window.GetProperties()
 *
 * @sa CreateWindowWithProperties
 * @sa Window.GetProperties
 */
namespace prop::Window {

constexpr auto SHAPE_POINTER =
  SDL_PROP_WINDOW_SHAPE_POINTER; ///< Pointer to shape.

constexpr auto HDR_ENABLED_BOOLEAN =
  SDL_PROP_WINDOW_HDR_ENABLED_BOOLEAN; ///< Hdr enabled enabled.

constexpr auto SDR_WHITE_LEVEL_FLOAT =
  SDL_PROP_WINDOW_SDR_WHITE_LEVEL_FLOAT; ///< Float for sdr white level.

constexpr auto HDR_HEADROOM_FLOAT =
  SDL_PROP_WINDOW_HDR_HEADROOM_FLOAT; ///< Float for hdr headroom.

constexpr auto ANDROID_WINDOW_POINTER =
  SDL_PROP_WINDOW_ANDROID_WINDOW_POINTER; ///< Pointer to android window.

constexpr auto ANDROID_SURFACE_POINTER =
  SDL_PROP_WINDOW_ANDROID_SURFACE_POINTER; ///< Pointer to android surface.

constexpr auto UIKIT_WINDOW_POINTER =
  SDL_PROP_WINDOW_UIKIT_WINDOW_POINTER; ///< Pointer to uikit window.

constexpr auto UIKIT_METAL_VIEW_TAG_NUMBER =
  SDL_PROP_WINDOW_UIKIT_METAL_VIEW_TAG_NUMBER; ///< Number for uikit metal view
                                               ///< tag.

constexpr auto UIKIT_OPENGL_FRAMEBUFFER_NUMBER =
  SDL_PROP_WINDOW_UIKIT_OPENGL_FRAMEBUFFER_NUMBER; ///< Number for uikit opengl
                                                   ///< framebuffer.

constexpr auto UIKIT_OPENGL_RENDERBUFFER_NUMBER =
  SDL_PROP_WINDOW_UIKIT_OPENGL_RENDERBUFFER_NUMBER; ///< Number for uikit opengl
                                                    ///< renderbuffer.

constexpr auto UIKIT_OPENGL_RESOLVE_FRAMEBUFFER_NUMBER =
  SDL_PROP_WINDOW_UIKIT_OPENGL_RESOLVE_FRAMEBUFFER_NUMBER; ///< Number for uikit
                                                           ///< opengl resolve
                                                           ///< framebuffer.

constexpr auto KMSDRM_DEVICE_INDEX_NUMBER =
  SDL_PROP_WINDOW_KMSDRM_DEVICE_INDEX_NUMBER; ///< Number for kmsdrm device
                                              ///< index.

constexpr auto KMSDRM_DRM_FD_NUMBER =
  SDL_PROP_WINDOW_KMSDRM_DRM_FD_NUMBER; ///< Number for kmsdrm drm fd.

constexpr auto KMSDRM_GBM_DEVICE_POINTER =
  SDL_PROP_WINDOW_KMSDRM_GBM_DEVICE_POINTER; ///< Pointer to kmsdrm gbm device.

constexpr auto COCOA_WINDOW_POINTER =
  SDL_PROP_WINDOW_COCOA_WINDOW_POINTER; ///< Pointer to cocoa window.

constexpr auto COCOA_METAL_VIEW_TAG_NUMBER =
  SDL_PROP_WINDOW_COCOA_METAL_VIEW_TAG_NUMBER; ///< Number for cocoa metal view
                                               ///< tag.

#if SDL_VERSION_ATLEAST(3, 4, 0)

constexpr auto OPENVR_OVERLAY_ID_NUMBER =
  SDL_PROP_WINDOW_OPENVR_OVERLAY_ID_NUMBER; ///< Number for openvr overlay id.

#else

constexpr auto OPENVR_OVERLAY_ID_NUMBER = SDL_PROP_WINDOW_OPENVR_OVERLAY_ID;

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

constexpr auto VIVANTE_DISPLAY_POINTER =
  SDL_PROP_WINDOW_VIVANTE_DISPLAY_POINTER; ///< Pointer to vivante display.

constexpr auto VIVANTE_WINDOW_POINTER =
  SDL_PROP_WINDOW_VIVANTE_WINDOW_POINTER; ///< Pointer to vivante window.

constexpr auto VIVANTE_SURFACE_POINTER =
  SDL_PROP_WINDOW_VIVANTE_SURFACE_POINTER; ///< Pointer to vivante surface.

constexpr auto WIN32_HWND_POINTER =
  SDL_PROP_WINDOW_WIN32_HWND_POINTER; ///< Pointer to win32 hwnd.

constexpr auto WIN32_HDC_POINTER =
  SDL_PROP_WINDOW_WIN32_HDC_POINTER; ///< Pointer to win32 hdc.

constexpr auto WIN32_INSTANCE_POINTER =
  SDL_PROP_WINDOW_WIN32_INSTANCE_POINTER; ///< Pointer to win32 instance.

constexpr auto WAYLAND_DISPLAY_POINTER =
  SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER; ///< Pointer to wayland display.

constexpr auto WAYLAND_SURFACE_POINTER =
  SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER; ///< Pointer to wayland surface.

constexpr auto WAYLAND_VIEWPORT_POINTER =
  SDL_PROP_WINDOW_WAYLAND_VIEWPORT_POINTER; ///< Pointer to wayland viewport.

constexpr auto WAYLAND_EGL_WINDOW_POINTER =
  SDL_PROP_WINDOW_WAYLAND_EGL_WINDOW_POINTER; ///< Pointer to wayland egl
                                              ///< window.

constexpr auto WAYLAND_XDG_SURFACE_POINTER =
  SDL_PROP_WINDOW_WAYLAND_XDG_SURFACE_POINTER; ///< Pointer to wayland xdg
                                               ///< surface.

constexpr auto WAYLAND_XDG_TOPLEVEL_POINTER =
  SDL_PROP_WINDOW_WAYLAND_XDG_TOPLEVEL_POINTER; ///< Pointer to wayland xdg
                                                ///< toplevel.

constexpr auto WAYLAND_XDG_TOPLEVEL_EXPORT_HANDLE_STRING =
  SDL_PROP_WINDOW_WAYLAND_XDG_TOPLEVEL_EXPORT_HANDLE_STRING; ///< String for
                                                             ///< wayland xdg
                                                             ///< toplevel
                                                             ///< export handle.

constexpr auto WAYLAND_XDG_POPUP_POINTER =
  SDL_PROP_WINDOW_WAYLAND_XDG_POPUP_POINTER; ///< Pointer to wayland xdg popup.

constexpr auto WAYLAND_XDG_POSITIONER_POINTER =
  SDL_PROP_WINDOW_WAYLAND_XDG_POSITIONER_POINTER; ///< Pointer to wayland xdg
                                                  ///< positioner.

constexpr auto X11_DISPLAY_POINTER =
  SDL_PROP_WINDOW_X11_DISPLAY_POINTER; ///< Pointer to x11 display.

constexpr auto X11_SCREEN_NUMBER =
  SDL_PROP_WINDOW_X11_SCREEN_NUMBER; ///< Number for x11 screen.

constexpr auto X11_WINDOW_NUMBER =
  SDL_PROP_WINDOW_X11_WINDOW_NUMBER; ///< Number for x11 window.

#if SDL_VERSION_ATLEAST(3, 4, 0)

constexpr auto EMSCRIPTEN_CANVAS_ID_STRING =
  SDL_PROP_WINDOW_EMSCRIPTEN_CANVAS_ID_STRING; ///< String for emscripten canvas
                                               ///< id.

constexpr auto EMSCRIPTEN_KEYBOARD_ELEMENT_STRING =
  SDL_PROP_WINDOW_EMSCRIPTEN_KEYBOARD_ELEMENT_STRING; ///< String for emscripten
                                                      ///< keyboard element.

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

} // namespace prop::Window

/**
 * Get the window flags.
 *
 * @param window the window to query.
 * @returns a mask of the WindowFlags associated with `window`.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateWindow
 * @sa HideWindow
 * @sa MaximizeWindow
 * @sa MinimizeWindow
 * @sa SetWindowFullscreen
 * @sa SetWindowMouseGrab
 * @sa SetWindowFillDocument
 * @sa ShowWindow
 */
inline WindowFlags GetWindowFlags(WindowRef window)
{
  return SDL_GetWindowFlags(window);
}

inline WindowFlags WindowBase::GetFlags() const
{
  return SDL::GetWindowFlags(get());
}

/**
 * Set the title of a window.
 *
 * This string is expected to be in UTF-8 encoding.
 *
 * @param window the window to change.
 * @param title the desired window title in UTF-8 format.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowTitle
 */
inline void SetWindowTitle(WindowRef window, StringParam title)
{
  CheckError(SDL_SetWindowTitle(window, title));
}

inline void WindowBase::SetTitle(StringParam title)
{
  SDL::SetWindowTitle(get(), title);
}

/**
 * Get the title of a window.
 *
 * @param window the window to query.
 * @returns the title of the window in UTF-8 format or "" if there is no title.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowTitle
 */
inline const char* GetWindowTitle(WindowRef window)
{
  return SDL_GetWindowTitle(window);
}

inline const char* WindowBase::GetTitle() const
{
  return SDL::GetWindowTitle(get());
}

/**
 * Set the icon for a window.
 *
 * If this function is passed a surface with alternate representations added
 * using AddSurfaceAlternateImage(), the surface will be interpreted as the
 * content to be used for 100% display scale, and the alternate representations
 * will be used for high DPI situations. For example, if the original surface is
 * 32x32, then on a 2x macOS display or 200% display scale on Windows, a 64x64
 * version of the image will be used, if available. If a matching version of the
 * image isn't available, the closest larger size image will be downscaled to
 * the appropriate size and be used instead, if available. Otherwise, the
 * closest smaller image will be upscaled and be used instead.
 *
 * @param window the window to change.
 * @param icon an Surface structure containing the icon for the window.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa AddSurfaceAlternateImage
 */
inline void SetWindowIcon(WindowRef window, SurfaceRef icon)
{
  CheckError(SDL_SetWindowIcon(window, icon));
}

inline void WindowBase::SetIcon(SurfaceRef icon)
{
  SDL::SetWindowIcon(get(), icon);
}

/**
 * Request that the window's position be set.
 *
 * If the window is in an exclusive fullscreen or maximized state, this request
 * has no effect.
 *
 * This can be used to reposition fullscreen-desktop windows onto a different
 * display, however, as exclusive fullscreen windows are locked to a specific
 * display, they can only be repositioned programmatically via
 * SetWindowFullscreenMode().
 *
 * On some windowing systems this request is asynchronous and the new
 * coordinates may not have have been applied immediately upon the return of
 * this function. If an immediate change is required, call SyncWindow() to block
 * until the changes have taken effect.
 *
 * When the window position changes, an EVENT_WINDOW_MOVED event will be emitted
 * with the window's new coordinates. Note that the new coordinates may not
 * match the exact coordinates requested, as some windowing systems can restrict
 * the position of the window in certain scenarios (e.g. constraining the
 * position so the window is always within desktop bounds). Additionally, as
 * this is just a request, it can be denied by the windowing system.
 *
 * @param window the window to reposition.
 * @param p the coordinates of the window, or `WINDOWPOS_CENTERED` or
 *          `WINDOWPOS_UNDEFINED`.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowPosition
 * @sa SyncWindow
 */
inline void SetWindowPosition(WindowRef window, const PointRaw& p)
{
  CheckError(SDL_SetWindowPosition(window, p.x, p.y));
}

inline void WindowBase::SetPosition(const PointRaw& p)
{
  SDL::SetWindowPosition(get(), p);
}

/**
 * Get the position of a window.
 *
 * This is the current position of the window as last reported by the windowing
 * system.
 *
 * If you do not need the value for one of the positions a nullptr may be passed
 * in the `x` or `y` parameter.
 *
 * @param window the window to query.
 * @param x a pointer filled in with the x position of the window, may be
 *          nullptr.
 * @param y a pointer filled in with the y position of the window, may be
 *          nullptr.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowPosition
 */
inline void GetWindowPosition(WindowRef window, int* x, int* y)
{
  CheckError(SDL_GetWindowPosition(window, x, y));
}

/**
 * Get the position of a window.
 *
 * This is the current position of the window as last reported by the windowing
 * system.
 *
 * If you do not need the value for one of the positions a nullptr may be passed
 * in the `x` or `y` parameter.
 *
 * @param window the window to query.
 * @returns the position on success.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowPosition
 */
inline Point GetWindowPosition(WindowRef window)
{
  Point p;
  GetWindowPosition(window, &p.x, &p.y);
  return p;
}

inline void WindowBase::GetPosition(int* x, int* y) const
{
  SDL::GetWindowPosition(get(), x, y);
}

inline Point WindowBase::GetPosition() const
{
  return SDL::GetWindowPosition(get());
}

/**
 * Request that the size of a window's client area be set.
 *
 * If the window is in a fullscreen or maximized state, this request has no
 * effect.
 *
 * To change the exclusive fullscreen mode of a window, use
 * SetWindowFullscreenMode().
 *
 * On some windowing systems, this request is asynchronous and the new window
 * size may not have have been applied immediately upon the return of this
 * function. If an immediate change is required, call SyncWindow() to block
 * until the changes have taken effect.
 *
 * When the window size changes, an EVENT_WINDOW_RESIZED event will be emitted
 * with the new window dimensions. Note that the new dimensions may not match
 * the exact size requested, as some windowing systems can restrict the window
 * size in certain scenarios (e.g. constraining the size of the content area to
 * remain within the usable desktop bounds). Additionally, as this is just a
 * request, it can be denied by the windowing system.
 *
 * @param window the window to change.
 * @param size the width and height of the window, must be > 0.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowSize
 * @sa SetWindowFullscreenMode
 * @sa SyncWindow
 */
inline void SetWindowSize(WindowRef window, const PointRaw& size)
{
  CheckError(SDL_SetWindowSize(window, size.x, size.y));
}

inline void WindowBase::SetSize(const PointRaw& size)
{
  SDL::SetWindowSize(get(), size);
}

/**
 * Get the size of a window's client area.
 *
 * The window pixel size may differ from its window coordinate size if the
 * window is on a high pixel density display. Use GetWindowSizeInPixels() or
 * GetRenderOutputSize() to get the real client area size in pixels.
 *
 * @param window the window to query the width and height from.
 * @param w a pointer filled in with the width of the window, may be nullptr.
 * @param h a pointer filled in with the height of the window, may be nullptr.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetRenderOutputSize
 * @sa GetWindowSizeInPixels
 * @sa SetWindowSize
 * @sa EVENT_WINDOW_RESIZED
 */
inline void GetWindowSize(WindowRef window, int* w, int* h)
{
  CheckError(SDL_GetWindowSize(window, w, h));
}

/**
 * Get the size of a window's client area.
 *
 * The window pixel size may differ from its window coordinate size if the
 * window is on a high pixel density display. Use GetWindowSizeInPixels() or
 * GetRenderOutputSize() to get the real client area size in pixels.
 *
 * @param window the window to query the width and height from.
 * @returns a point with width and height on success
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetRenderOutputSize
 * @sa GetWindowSizeInPixels
 * @sa SetWindowSize
 * @sa EVENT_WINDOW_RESIZED
 */
inline Point GetWindowSize(WindowRef window)
{
  Point p;
  GetWindowSize(window, &p.x, &p.y);
  return p;
}

inline void WindowBase::GetSize(int* w, int* h) const
{
  SDL::GetWindowSize(get(), w, h);
}

inline Point WindowBase::GetSize() const { return SDL::GetWindowSize(get()); }

/**
 * @brief Request the window's position and size to be set.
 *
 * @param window the window to query the width and height from.
 * @param rect the rect containing the new coordinates
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @sa WindowRef.SetPosition()
 * @sa WindowRef.SetSize()
 */
inline void SetWindowRect(WindowRef window, Rect rect)
{
  SetWindowPosition(window, rect.GetTopLeft());
  SetWindowSize(window, rect.GetSize());
}

inline void WindowBase::SetRect(Rect rect) { SDL::SetWindowRect(get(), rect); }

/**
 * Get the position and client size of a window.
 *
 * This is the current position of the window as last reported by the
 * windowing system.
 *
 * The window pixel size may differ from its window coordinate size if the
 * window is on a high pixel density display. Use Window.GetSizeInPixels()
 * or RendererRef.GetOutputSize() to get the real client area size in pixels.
 *
 * @param window the window to query the width and height from.
 * @return Rect with the position and size
 * @throws Error on failure.
 */
inline Rect GetWindowRect(WindowRef window)
{
  return Rect{GetWindowPosition(window), GetWindowSize(window)};
}

inline Rect WindowBase::GetRect() const { return SDL::GetWindowRect(get()); }

/**
 * Get the safe area for this window.
 *
 * Some devices have portions of the screen which are partially obscured or not
 * interactive, possibly due to on-screen controls, curved edges, camera
 * notches, TV overscan, etc. This function provides the area of the window
 * which is safe to have interactable content. You should continue rendering
 * into the rest of the window, but it should not contain visually important or
 * interactable content.
 *
 * @param window the window to query.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline Rect GetWindowSafeArea(WindowRef window)
{
  Rect rect;
  CheckError(SDL_GetWindowSafeArea(window, &rect));
  return rect;
}

inline Rect WindowBase::GetSafeArea() const
{
  return SDL::GetWindowSafeArea(get());
}

/**
 * Request that the aspect ratio of a window's client area be set.
 *
 * The aspect ratio is the ratio of width divided by height, e.g. 2560x1600
 * would be 1.6. Larger aspect ratios are wider and smaller aspect ratios are
 * narrower.
 *
 * If, at the time of this request, the window in a fixed-size state, such as
 * maximized or fullscreen, the request will be deferred until the window exits
 * this state and becomes resizable again.
 *
 * On some windowing systems, this request is asynchronous and the new window
 * aspect ratio may not have have been applied immediately upon the return of
 * this function. If an immediate change is required, call SyncWindow() to block
 * until the changes have taken effect.
 *
 * When the window size changes, an EVENT_WINDOW_RESIZED event will be emitted
 * with the new window dimensions. Note that the new dimensions may not match
 * the exact aspect ratio requested, as some windowing systems can restrict the
 * window size in certain scenarios (e.g. constraining the size of the content
 * area to remain within the usable desktop bounds). Additionally, as this is
 * just a request, it can be denied by the windowing system.
 *
 * @param window the window to change.
 * @param min_aspect the minimum aspect ratio of the window, or 0.0f for no
 *                   limit.
 * @param max_aspect the maximum aspect ratio of the window, or 0.0f for no
 *                   limit.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowAspectRatio
 * @sa SyncWindow
 */
inline void SetWindowAspectRatio(WindowRef window,
                                 float min_aspect,
                                 float max_aspect)
{
  CheckError(SDL_SetWindowAspectRatio(window, min_aspect, max_aspect));
}

inline void WindowBase::SetAspectRatio(float min_aspect, float max_aspect)
{
  SDL::SetWindowAspectRatio(get(), min_aspect, max_aspect);
}

/**
 * Get the aspect ratio of a window's client area.
 *
 * @param window the window to query the width and height from.
 * @param min_aspect a pointer filled in with the minimum aspect ratio of the
 *                   window, may be nullptr.
 * @param max_aspect a pointer filled in with the maximum aspect ratio of the
 *                   window, may be nullptr.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowAspectRatio
 */
inline void GetWindowAspectRatio(WindowRef window,
                                 float* min_aspect,
                                 float* max_aspect)
{
  CheckError(SDL_GetWindowAspectRatio(window, min_aspect, max_aspect));
}

inline void WindowBase::GetAspectRatio(float* min_aspect,
                                       float* max_aspect) const
{
  SDL::GetWindowAspectRatio(get(), min_aspect, max_aspect);
}

/**
 * Get the size of a window's borders (decorations) around the client area.
 *
 * Note: If this function fails (returns false), the size values will be
 * initialized to 0, 0, 0, 0 (if a non-nullptr pointer is provided), as if the
 * window in question was borderless.
 *
 * Note: This function may fail on systems where the window has not yet been
 * decorated by the display server (for example, immediately after calling
 * CreateWindow). It is recommended that you wait at least until the window has
 * been presented and composited, so that the window system has a chance to
 * decorate the window and provide the border dimensions to SDL.
 *
 * This function also returns false if getting the information is not supported.
 *
 * @param window the window to query the size values of the border (decorations)
 *               from.
 * @param top pointer to variable for storing the size of the top border;
 *            nullptr is permitted.
 * @param left pointer to variable for storing the size of the left border;
 *             nullptr is permitted.
 * @param bottom pointer to variable for storing the size of the bottom border;
 *               nullptr is permitted.
 * @param right pointer to variable for storing the size of the right border;
 *              nullptr is permitted.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowSize
 */
inline void GetWindowBordersSize(WindowRef window,
                                 int* top,
                                 int* left,
                                 int* bottom,
                                 int* right)
{
  CheckError(SDL_GetWindowBordersSize(window, top, left, bottom, right));
}

inline void WindowBase::GetBordersSize(int* top,
                                       int* left,
                                       int* bottom,
                                       int* right) const
{
  SDL::GetWindowBordersSize(get(), top, left, bottom, right);
}

/**
 * Get the size of a window's client area, in pixels.
 *
 * @param window the window from which the drawable size should be queried.
 * @param w a pointer to variable for storing the width in pixels, may be
 *          nullptr.
 * @param h a pointer to variable for storing the height in pixels, may be
 *          nullptr.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateWindow
 * @sa GetWindowSize
 */
inline void GetWindowSizeInPixels(WindowRef window, int* w, int* h)
{
  CheckError(SDL_GetWindowSizeInPixels(window, w, h));
}

/**
 * Get the size of a window's client area, in pixels.
 *
 * @param window the window from which the drawable size should be queried.
 * @returns the size on success or std::nullopt on failure; call GetError()
 * for more information.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreateWindow
 * @sa GetWindowSize
 */
inline Point GetWindowSizeInPixels(WindowRef window)
{
  Point p;
  GetWindowSizeInPixels(window, &p.x, &p.y);
  return p;
}

inline void WindowBase::GetSizeInPixels(int* w, int* h) const
{
  SDL::GetWindowSizeInPixels(get(), w, h);
}

inline Point WindowBase::GetSizeInPixels() const
{
  return SDL::GetWindowSizeInPixels(get());
}

/**
 * Set the minimum size of a window's client area.
 *
 * @param window the window to change.
 * @param p the minimum width and height of the window, or 0 for no limit.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowMinimumSize
 * @sa SetWindowMaximumSize
 */
inline void SetWindowMinimumSize(WindowRef window, const PointRaw& p)
{
  CheckError(SDL_SetWindowMinimumSize(window, p.x, p.y));
}

inline void WindowBase::SetMinimumSize(const PointRaw& p)
{
  SDL::SetWindowMinimumSize(get(), p);
}

/**
 * Get the minimum size of a window's client area.
 *
 * @param window the window to query.
 * @param w a pointer filled in with the minimum width of the window, may be
 *          nullptr.
 * @param h a pointer filled in with the minimum height of the window, may be
 *          nullptr.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowMaximumSize
 * @sa SetWindowMinimumSize
 */
inline void GetWindowMinimumSize(WindowRef window, int* w, int* h)
{
  CheckError(SDL_GetWindowMinimumSize(window, w, h));
}

inline void WindowBase::GetMinimumSize(int* w, int* h) const
{
  SDL::GetWindowMinimumSize(get(), w, h);
}

/**
 * Set the maximum size of a window's client area.
 *
 * @param window the window to change.
 * @param p the maximum width and height of the window, or 0 for no limit.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowMaximumSize
 * @sa SetWindowMinimumSize
 */
inline void SetWindowMaximumSize(WindowRef window, const PointRaw& p)
{
  CheckError(SDL_SetWindowMaximumSize(window, p.x, p.y));
}

inline void WindowBase::SetMaximumSize(const PointRaw& p)
{
  SDL::SetWindowMaximumSize(get(), p);
}

/**
 * Get the maximum size of a window's client area.
 *
 * @param window the window to query.
 * @param w a pointer filled in with the maximum width of the window, may be
 *          nullptr.
 * @param h a pointer filled in with the maximum height of the window, may be
 *          nullptr.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowMinimumSize
 * @sa SetWindowMaximumSize
 */
inline void GetWindowMaximumSize(WindowRef window, int* w, int* h)
{
  CheckError(SDL_GetWindowMaximumSize(window, w, h));
}

inline void WindowBase::GetMaximumSize(int* w, int* h) const
{
  SDL::GetWindowMaximumSize(get(), w, h);
}

/**
 * Set the border state of a window.
 *
 * This will add or remove the window's `WINDOW_BORDERLESS` flag and add or
 * remove the border from the actual window. This is a no-op if the window's
 * border already matches the requested state.
 *
 * You can't change the border state of a fullscreen window.
 *
 * @param window the window of which to change the border state.
 * @param bordered false to remove border, true to add border.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowFlags
 */
inline void SetWindowBordered(WindowRef window, bool bordered)
{
  CheckError(SDL_SetWindowBordered(window, bordered));
}

inline void WindowBase::SetBordered(bool bordered)
{
  SDL::SetWindowBordered(get(), bordered);
}

/**
 * Set the user-resizable state of a window.
 *
 * This will add or remove the window's `WINDOW_RESIZABLE` flag and
 * allow/disallow user resizing of the window. This is a no-op if the window's
 * resizable state already matches the requested state.
 *
 * You can't change the resizable state of a fullscreen window.
 *
 * @param window the window of which to change the resizable state.
 * @param resizable true to allow resizing, false to disallow.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowFlags
 */
inline void SetWindowResizable(WindowRef window, bool resizable)
{
  CheckError(SDL_SetWindowResizable(window, resizable));
}

inline void WindowBase::SetResizable(bool resizable)
{
  SDL::SetWindowResizable(get(), resizable);
}

/**
 * Set the window to always be above the others.
 *
 * This will add or remove the window's `WINDOW_ALWAYS_ON_TOP` flag. This will
 * bring the window to the front and keep the window above the rest.
 *
 * @param window the window of which to change the always on top state.
 * @param on_top true to set the window always on top, false to disable.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowFlags
 */
inline void SetWindowAlwaysOnTop(WindowRef window, bool on_top)
{
  CheckError(SDL_SetWindowAlwaysOnTop(window, on_top));
}

inline void WindowBase::SetAlwaysOnTop(bool on_top)
{
  SDL::SetWindowAlwaysOnTop(get(), on_top);
}

#if SDL_VERSION_ATLEAST(3, 4, 0)

/**
 * Set the window to fill the current document space (Emscripten only).
 *
 * This will add or remove the window's `WINDOW_FILL_DOCUMENT` flag.
 *
 * Currently this flag only applies to the Emscripten target.
 *
 * When enabled, the canvas element fills the entire document. Resize events
 * will be generated as the browser window is resized, as that will adjust the
 * canvas size as well. The canvas will cover anything else on the page,
 * including any controls provided by Emscripten in its generated HTML file (in
 * fact, any elements on the page that aren't the canvas will be moved into a
 * hidden `div` element).
 *
 * Often times this is desirable for a browser-based game, but it means several
 * things that we expect of an SDL window on other platforms might not work as
 * expected, such as minimum window sizes and aspect ratios.
 *
 * @param window the window of which to change the fill-document state.
 * @param fill true to set the window to fill the document, false to disable.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.4.0.
 *
 * @sa GetWindowFlags
 */
inline void SetWindowFillDocument(WindowRef window, bool fill)
{
  CheckError(SDL_SetWindowFillDocument(window, fill));
}

inline void WindowBase::SetFillDocument(bool fill)
{
  SDL::SetWindowFillDocument(get(), fill);
}

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

/**
 * Show a window.
 *
 * @param window the window to show.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa HideWindow
 * @sa RaiseWindow
 */
inline void ShowWindow(WindowRef window) { CheckError(SDL_ShowWindow(window)); }

inline void WindowBase::Show() { SDL::ShowWindow(get()); }

/**
 * Hide a window.
 *
 * @param window the window to hide.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa ShowWindow
 * @sa WINDOW_HIDDEN
 */
inline void HideWindow(WindowRef window) { CheckError(SDL_HideWindow(window)); }

inline void WindowBase::Hide() { SDL::HideWindow(get()); }

/**
 * Request that a window be raised above other windows and gain the input focus.
 *
 * The result of this request is subject to desktop window manager policy,
 * particularly if raising the requested window would result in stealing focus
 * from another application. If the window is successfully raised and gains
 * input focus, an EVENT_WINDOW_FOCUS_GAINED event will be emitted, and the
 * window will have the WINDOW_INPUT_FOCUS flag set.
 *
 * @param window the window to raise.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void RaiseWindow(WindowRef window)
{
  CheckError(SDL_RaiseWindow(window));
}

inline void WindowBase::Raise() { SDL::RaiseWindow(get()); }

/**
 * Request that the window be made as large as possible.
 *
 * Non-resizable windows can't be maximized. The window must have the
 * WINDOW_RESIZABLE flag set, or this will have no effect.
 *
 * On some windowing systems this request is asynchronous and the new window
 * state may not have have been applied immediately upon the return of this
 * function. If an immediate change is required, call SyncWindow() to block
 * until the changes have taken effect.
 *
 * When the window state changes, an EVENT_WINDOW_MAXIMIZED event will be
 * emitted. Note that, as this is just a request, the windowing system can deny
 * the state change.
 *
 * When maximizing a window, whether the constraints set via
 * SetWindowMaximumSize() are honored depends on the policy of the window
 * manager. Win32 and macOS enforce the constraints when maximizing, while X11
 * and Wayland window managers may vary.
 *
 * @param window the window to maximize.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa MinimizeWindow
 * @sa RestoreWindow
 * @sa SyncWindow
 */
inline void MaximizeWindow(WindowRef window)
{
  CheckError(SDL_MaximizeWindow(window));
}

inline void WindowBase::Maximize() { SDL::MaximizeWindow(get()); }

/**
 * Request that the window be minimized to an iconic representation.
 *
 * If the window is in a fullscreen state, this request has no direct effect. It
 * may alter the state the window is returned to when leaving fullscreen.
 *
 * On some windowing systems this request is asynchronous and the new window
 * state may not have been applied immediately upon the return of this function.
 * If an immediate change is required, call SyncWindow() to block until the
 * changes have taken effect.
 *
 * When the window state changes, an EVENT_WINDOW_MINIMIZED event will be
 * emitted. Note that, as this is just a request, the windowing system can deny
 * the state change.
 *
 * @param window the window to minimize.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa MaximizeWindow
 * @sa RestoreWindow
 * @sa SyncWindow
 */
inline void MinimizeWindow(WindowRef window)
{
  CheckError(SDL_MinimizeWindow(window));
}

inline void WindowBase::Minimize() { SDL::MinimizeWindow(get()); }

/**
 * Request that the size and position of a minimized or maximized window be
 * restored.
 *
 * If the window is in a fullscreen state, this request has no direct effect. It
 * may alter the state the window is returned to when leaving fullscreen.
 *
 * On some windowing systems this request is asynchronous and the new window
 * state may not have have been applied immediately upon the return of this
 * function. If an immediate change is required, call SyncWindow() to block
 * until the changes have taken effect.
 *
 * When the window state changes, an EVENT_WINDOW_RESTORED event will be
 * emitted. Note that, as this is just a request, the windowing system can deny
 * the state change.
 *
 * @param window the window to restore.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa MaximizeWindow
 * @sa MinimizeWindow
 * @sa SyncWindow
 */
inline void RestoreWindow(WindowRef window)
{
  CheckError(SDL_RestoreWindow(window));
}

inline void WindowBase::Restore() { SDL::RestoreWindow(get()); }

/**
 * Request that the window's fullscreen state be changed.
 *
 * By default a window in fullscreen state uses borderless fullscreen desktop
 * mode, but a specific exclusive display mode can be set using
 * SetWindowFullscreenMode().
 *
 * On some windowing systems this request is asynchronous and the new fullscreen
 * state may not have have been applied immediately upon the return of this
 * function. If an immediate change is required, call SyncWindow() to block
 * until the changes have taken effect.
 *
 * When the window state changes, an EVENT_WINDOW_ENTER_FULLSCREEN or
 * EVENT_WINDOW_LEAVE_FULLSCREEN event will be emitted. Note that, as this is
 * just a request, it can be denied by the windowing system.
 *
 * @param window the window to change.
 * @param fullscreen true for fullscreen mode, false for windowed mode.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowFullscreenMode
 * @sa SetWindowFullscreenMode
 * @sa SyncWindow
 * @sa WINDOW_FULLSCREEN
 */
inline void SetWindowFullscreen(WindowRef window, bool fullscreen)
{
  CheckError(SDL_SetWindowFullscreen(window, fullscreen));
}

inline void WindowBase::SetFullscreen(bool fullscreen)
{
  SDL::SetWindowFullscreen(get(), fullscreen);
}

/**
 * Block until any pending window state is finalized.
 *
 * On asynchronous windowing systems, this acts as a synchronization barrier for
 * pending window state. It will attempt to wait until any pending window state
 * has been applied and is guaranteed to return within finite time. Note that
 * for how long it can potentially block depends on the underlying window
 * system, as window state changes may involve somewhat lengthy animations that
 * must complete before the window is in its final requested state.
 *
 * On windowing systems where changes are immediate, this does nothing.
 *
 * @param window the window for which to wait for the pending state to be
 *               applied.
 * @returns true on success or false if the operation timed out before the
 *          window was in the requested state.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowSize
 * @sa SetWindowPosition
 * @sa SetWindowFullscreen
 * @sa MinimizeWindow
 * @sa MaximizeWindow
 * @sa RestoreWindow
 * @sa SDL_HINT_VIDEO_SYNC_WINDOW_OPERATIONS
 */
inline bool SyncWindow(WindowRef window) { return SDL_SyncWindow(window); }

inline bool WindowBase::Sync() { return SDL::SyncWindow(get()); }

/**
 * Return whether the window has a surface associated with it.
 *
 * @param window the window to query.
 * @returns true if there is a surface associated with the window, or false
 *          otherwise.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowSurface
 */
inline bool WindowHasSurface(WindowRef window)
{
  return SDL_WindowHasSurface(window);
}

inline bool WindowBase::HasSurface() const
{
  return SDL::WindowHasSurface(get());
}

/**
 * Get the SDL surface associated with the window.
 *
 * A new surface will be created with the optimal format for the window, if
 * necessary. This surface will be freed when the window is destroyed. Do not
 * free this surface.
 *
 * This surface will be invalidated if the window is resized. After resizing a
 * window this function must be called again to return a valid surface.
 *
 * You may not combine this with 3D or the rendering API on this window.
 *
 * This function is affected by `SDL_HINT_FRAMEBUFFER_ACCELERATION`.
 *
 * @param window the window to query.
 * @returns the surface associated with the window on success.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa DestroyWindowSurface
 * @sa WindowHasSurface
 * @sa UpdateWindowSurface
 * @sa UpdateWindowSurfaceRects
 */
inline Surface GetWindowSurface(WindowRef window)
{
  return Surface::borrow(CheckError(SDL_GetWindowSurface(window)));
}

inline Surface WindowBase::GetSurface() { return SDL::GetWindowSurface(get()); }

/**
 * Toggle VSync for the window surface.
 *
 * When a window surface is created, vsync defaults to
 * WINDOW_SURFACE_VSYNC_DISABLED.
 *
 * The `vsync` parameter can be 1 to synchronize present with every vertical
 * refresh, 2 to synchronize present with every second vertical refresh, etc.,
 * WINDOW_SURFACE_VSYNC_ADAPTIVE for late swap tearing (adaptive vsync), or
 * WINDOW_SURFACE_VSYNC_DISABLED to disable. Not every value is supported by
 * every driver, so you should check the return value to see whether the
 * requested setting is supported.
 *
 * @param window the window.
 * @param vsync the vertical refresh sync interval.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowSurfaceVSync
 */
inline void SetWindowSurfaceVSync(WindowRef window, int vsync)
{
  CheckError(SDL_SetWindowSurfaceVSync(window, vsync));
}

inline void WindowBase::SetSurfaceVSync(int vsync)
{
  SDL::SetWindowSurfaceVSync(get(), vsync);
}

/// Constant to disable vsync
constexpr int WINDOW_SURFACE_VSYNC_DISABLED = SDL_WINDOW_SURFACE_VSYNC_DISABLED;

/// Constant to enable adaptive vsync
constexpr int WINDOW_SURFACE_VSYNC_ADAPTIVE = SDL_WINDOW_SURFACE_VSYNC_ADAPTIVE;

/**
 * Get VSync for the window surface.
 *
 * @param window the window to query.
 * @returns an int with the current vertical refresh sync interval. See
 *          SetWindowSurfaceVSync() for the meaning of the value.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowSurfaceVSync
 */
inline int GetWindowSurfaceVSync(WindowRef window)
{
  int vsync;
  CheckError(SDL_GetWindowSurfaceVSync(window, &vsync));
  return vsync;
}

inline int WindowBase::GetSurfaceVSync() const
{
  return SDL::GetWindowSurfaceVSync(get());
}

/**
 * Copy the window surface to the screen.
 *
 * This is the function you use to reflect any changes to the surface on the
 * screen.
 *
 * This function is equivalent to the SDL 1.2 API SDL_Flip().
 *
 * @param window the window to update.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowSurface
 * @sa UpdateWindowSurfaceRects
 */
inline void UpdateWindowSurface(WindowRef window)
{
  CheckError(SDL_UpdateWindowSurface(window));
}

inline void WindowBase::UpdateSurface() { SDL::UpdateWindowSurface(get()); }

/**
 * Copy areas of the window surface to the screen.
 *
 * This is the function you use to reflect changes to portions of the surface on
 * the screen.
 *
 * This function is equivalent to the SDL 1.2 API SDL_UpdateRects().
 *
 * Note that this function will update _at least_ the rectangles specified, but
 * this is only intended as an optimization; in practice, this might update more
 * of the screen (or all of the screen!), depending on what method SDL uses to
 * send pixels to the system.
 *
 * @param window the window to update.
 * @param rects an array of Rect structures representing areas of the surface to
 *              copy, in pixels.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowSurface
 * @sa UpdateWindowSurface
 */
inline void UpdateWindowSurfaceRects(WindowRef window,
                                     SpanRef<const RectRaw> rects)
{
  CheckError(SDL_UpdateWindowSurfaceRects(
    window, rects.data(), narrowS32(rects.size())));
}

inline void WindowBase::UpdateSurfaceRects(SpanRef<const RectRaw> rects)
{
  SDL::UpdateWindowSurfaceRects(get(), rects);
}

/**
 * Destroy the surface associated with the window.
 *
 * @param window the window to update.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowSurface
 * @sa WindowHasSurface
 */
inline void DestroyWindowSurface(WindowRef window)
{
  CheckError(SDL_DestroyWindowSurface(window));
}

inline void WindowBase::DestroySurface() { SDL::DestroyWindowSurface(get()); }

/**
 * Set a window's keyboard grab mode.
 *
 * Keyboard grab enables capture of system keyboard shortcuts like Alt+Tab or
 * the Meta/Super key. Note that not all system keyboard shortcuts can be
 * captured by applications (one example is Ctrl+Alt+Del on Windows).
 *
 * This is primarily intended for specialized applications such as VNC clients
 * or VM frontends. Normal games should not use keyboard grab.
 *
 * When keyboard grab is enabled, SDL will continue to handle Alt+Tab when the
 * window is full-screen to ensure the user is not trapped in your application.
 * If you have a custom keyboard shortcut to exit fullscreen mode, you may
 * suppress this behavior with `SDL_HINT_ALLOW_ALT_TAB_WHILE_GRABBED`.
 *
 * If the caller enables a grab while another window is currently grabbed, the
 * other window loses its grab in favor of the caller's window.
 *
 * @param window the window for which the keyboard grab mode should be set.
 * @param grabbed this is true to grab keyboard, and false to release.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowKeyboardGrab
 * @sa SetWindowMouseGrab
 */
inline void SetWindowKeyboardGrab(WindowRef window, bool grabbed)
{
  CheckError(SDL_SetWindowKeyboardGrab(window, grabbed));
}

inline void WindowBase::SetKeyboardGrab(bool grabbed)
{
  SDL::SetWindowKeyboardGrab(get(), grabbed);
}

/**
 * Set a window's mouse grab mode.
 *
 * Mouse grab confines the mouse cursor to the window.
 *
 * @param window the window for which the mouse grab mode should be set.
 * @param grabbed this is true to grab mouse, and false to release.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowMouseRect
 * @sa SetWindowMouseRect
 * @sa SetWindowKeyboardGrab
 */
inline void SetWindowMouseGrab(WindowRef window, bool grabbed)
{
  CheckError(SDL_SetWindowMouseGrab(window, grabbed));
}

inline void WindowBase::SetMouseGrab(bool grabbed)
{
  SDL::SetWindowMouseGrab(get(), grabbed);
}

/**
 * Get a window's keyboard grab mode.
 *
 * @param window the window to query.
 * @returns true if keyboard is grabbed, and false otherwise.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowKeyboardGrab
 */
inline bool GetWindowKeyboardGrab(WindowRef window)
{
  return SDL_GetWindowKeyboardGrab(window);
}

inline bool WindowBase::GetKeyboardGrab() const
{
  return SDL::GetWindowKeyboardGrab(get());
}

/**
 * Get a window's mouse grab mode.
 *
 * @param window the window to query.
 * @returns true if mouse is grabbed, and false otherwise.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowMouseRect
 * @sa SetWindowMouseRect
 * @sa SetWindowMouseGrab
 * @sa SetWindowKeyboardGrab
 */
inline bool GetWindowMouseGrab(WindowRef window)
{
  return SDL_GetWindowMouseGrab(window);
}

inline bool WindowBase::GetMouseGrab() const
{
  return SDL::GetWindowMouseGrab(get());
}

/**
 * Get the window that currently has an input grab enabled.
 *
 * @returns the window if input is grabbed or nullptr otherwise.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowMouseGrab
 * @sa SetWindowKeyboardGrab
 */
inline WindowRef GetGrabbedWindow() { return SDL_GetGrabbedWindow(); }

inline WindowRef WindowBase::GetGrabbed() { return SDL::GetGrabbedWindow(); }

/**
 * Confines the cursor to the specified area of a window.
 *
 * Note that this does NOT grab the cursor, it only defines the area a cursor is
 * restricted to when the window has mouse focus.
 *
 * @param window the window that will be associated with the barrier.
 * @param rect a rectangle area in window-relative coordinates. If nullptr the
 *             barrier for the specified window will be destroyed.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowMouseRect
 * @sa GetWindowMouseGrab
 * @sa SetWindowMouseGrab
 */
inline void SetWindowMouseRect(WindowRef window, const RectRaw& rect)
{
  CheckError(SDL_SetWindowMouseRect(window, &rect));
}

inline void WindowBase::SetMouseRect(const RectRaw& rect)
{
  SDL::SetWindowMouseRect(get(), rect);
}

/**
 * Get the mouse confinement rectangle of a window.
 *
 * @param window the window to query.
 * @returns a pointer to the mouse confinement rectangle of a window, or nullptr
 *          if there isn't one.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowMouseRect
 * @sa GetWindowMouseGrab
 * @sa SetWindowMouseGrab
 */
inline const RectRaw* GetWindowMouseRect(WindowRef window)
{
  return SDL_GetWindowMouseRect(window);
}

inline const RectRaw* WindowBase::GetMouseRect() const
{
  return SDL::GetWindowMouseRect(get());
}

/**
 * Set the opacity for a window.
 *
 * The parameter `opacity` will be clamped internally between 0.0f (transparent)
 * and 1.0f (opaque).
 *
 * This function also returns false if setting the opacity isn't supported.
 *
 * @param window the window which will be made transparent or opaque.
 * @param opacity the opacity value (0.0f - transparent, 1.0f - opaque).
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GetWindowOpacity
 */
inline void SetWindowOpacity(WindowRef window, float opacity)
{
  CheckError(SDL_SetWindowOpacity(window, opacity));
}

inline void WindowBase::SetOpacity(float opacity)
{
  SDL::SetWindowOpacity(get(), opacity);
}

/**
 * Get the opacity of a window.
 *
 * If transparency isn't supported on this platform, opacity will be returned as
 * 1.0f without error.
 *
 * @param window the window to get the current opacity value from.
 * @returns the opacity, (0.0f - transparent, 1.0f - opaque), or -1.0f on
 *          failure; call GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowOpacity
 */
inline float GetWindowOpacity(WindowRef window)
{
  return SDL_GetWindowOpacity(window);
}

inline float WindowBase::GetOpacity() const
{
  return SDL::GetWindowOpacity(get());
}

/**
 * Set the window as a child of a parent window.
 *
 * If the window is already the child of an existing window, it will be
 * reparented to the new owner. Setting the parent window to nullptr unparents
 * the window and removes child window status.
 *
 * If a parent window is hidden or destroyed, the operation will be recursively
 * applied to child windows. Child windows hidden with the parent that did not
 * have their hidden status explicitly set will be restored when the parent is
 * shown.
 *
 * Attempting to set the parent of a window that is currently in the modal state
 * will fail. Use SetWindowModal() to cancel the modal status before attempting
 * to change the parent.
 *
 * Popup windows cannot change parents and attempts to do so will fail.
 *
 * Setting a parent window that is currently the sibling or descendent of the
 * child window results in undefined behavior.
 *
 * @param window the window that should become the child of a parent.
 * @param parent the new parent window for the child window.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowModal
 */
inline void SetWindowParent(WindowRef window, WindowRef parent)
{
  CheckError(SDL_SetWindowParent(window, parent));
}

inline void WindowBase::SetParent(WindowRef parent)
{
  SDL::SetWindowParent(get(), parent);
}

/**
 * Toggle the state of the window as modal.
 *
 * To enable modal status on a window, the window must currently be the child
 * window of a parent, or toggling modal status on will fail.
 *
 * @param window the window on which to set the modal state.
 * @param modal true to toggle modal status on, false to toggle it off.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa SetWindowParent
 * @sa WINDOW_MODAL
 */
inline void SetWindowModal(WindowRef window, bool modal)
{
  CheckError(SDL_SetWindowModal(window, modal));
}

inline void WindowBase::SetModal(bool modal)
{
  SDL::SetWindowModal(get(), modal);
}

/**
 * Set whether the window may have input focus.
 *
 * @param window the window to set focusable state.
 * @param focusable true to allow input focus, false to not allow input focus.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void SetWindowFocusable(WindowRef window, bool focusable)
{
  CheckError(SDL_SetWindowFocusable(window, focusable));
}

inline void WindowBase::SetFocusable(bool focusable)
{
  SDL::SetWindowFocusable(get(), focusable);
}

/**
 * Display the system-level window menu.
 *
 * This default window menu is provided by the system and on some platforms
 * provides functionality for setting or changing privileged state on the
 * window, such as moving it between workspaces or displays, or toggling the
 * always-on-top property.
 *
 * On platforms or desktops where this is unsupported, this function does
 * nothing.
 *
 * @param window the window for which the menu will be displayed.
 * @param p the coordinates of the menu, relative to the origin (top-left) of
 *          the client area.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void ShowWindowSystemMenu(WindowRef window, const PointRaw& p)
{
  CheckError(SDL_ShowWindowSystemMenu(window, p.x, p.y));
}

inline void WindowBase::ShowSystemMenu(const PointRaw& p)
{
  SDL::ShowWindowSystemMenu(get(), p);
}

/**
 * Provide a callback that decides if a window region has special properties.
 *
 * Normally windows are dragged and resized by decorations provided by the
 * system window manager (a title bar, borders, etc), but for some apps, it
 * makes sense to drag them from somewhere else inside the window itself; for
 * example, one might have a borderless window that wants to be draggable from
 * any part, or simulate its own title bar, etc.
 *
 * This function lets the app provide a callback that designates pieces of a
 * given window as special. This callback is run during event processing if we
 * need to tell the OS to treat a region of the window specially; the use of
 * this callback is known as "hit testing."
 *
 * Mouse input may not be delivered to your application if it is within a
 * special area; the OS will often apply that input to moving the window or
 * resizing the window and not deliver it to the application.
 *
 * Specifying nullptr for a callback disables hit-testing. Hit-testing is
 * disabled by default.
 *
 * Platforms that don't support this functionality will return false
 * unconditionally, even if you're attempting to disable hit-testing.
 *
 * Your callback may fire at any time, and its firing does not indicate any
 * specific behavior (for example, on Windows, this certainly might fire when
 * the OS is deciding whether to drag your window, but it fires for lots of
 * other reasons, too, some unrelated to anything you probably care about _and
 * when the mouse isn't actually at the location it is testing_). Since this can
 * fire at any time, you should try to keep your callback efficient, devoid of
 * allocations, etc.
 *
 * @param window the window to set hit-testing on.
 * @param callback the function to call when doing a hit-test.
 * @param callback_data an app-defined void pointer passed to **callback**.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void SetWindowHitTest(WindowRef window,
                             HitTest callback,
                             void* callback_data)
{
  CheckError(SDL_SetWindowHitTest(window, callback, callback_data));
}

/**
 * Provide a callback that decides if a window region has special properties.
 *
 * Normally windows are dragged and resized by decorations provided by the
 * system window manager (a title bar, borders, etc), but for some apps, it
 * makes sense to drag them from somewhere else inside the window itself; for
 * example, one might have a borderless window that wants to be draggable from
 * any part, or simulate its own title bar, etc.
 *
 * This function lets the app provide a callback that designates pieces of a
 * given window as special. This callback is run during event processing if we
 * need to tell the OS to treat a region of the window specially; the use of
 * this callback is known as "hit testing."
 *
 * Mouse input may not be delivered to your application if it is within a
 * special area; the OS will often apply that input to moving the window or
 * resizing the window and not deliver it to the application.
 *
 * Specifying nullptr for a callback disables hit-testing. Hit-testing is
 * disabled by default.
 *
 * Platforms that don't support this functionality will return false
 * unconditionally, even if you're attempting to disable hit-testing.
 *
 * Your callback may fire at any time, and its firing does not indicate any
 * specific behavior (for example, on Windows, this certainly might fire when
 * the OS is deciding whether to drag your window, but it fires for lots of
 * other reasons, too, some unrelated to anything you probably care about _and
 * when the mouse isn't actually at the location it is testing_). Since this can
 * fire at any time, you should try to keep your callback efficient, devoid of
 * allocations, etc.
 *
 * @param window the window to set hit-testing on.
 * @param callback the function to call when doing a hit-test.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void SetWindowHitTest(WindowRef window, HitTestCB callback)
{
  SetWindowHitTest(window, callback.wrapper, callback.data);
}

inline void WindowBase::SetHitTest(HitTest callback, void* callback_data)
{
  SDL::SetWindowHitTest(get(), callback, callback_data);
}

inline void WindowBase::SetHitTest(HitTestCB callback)
{
  SDL::SetWindowHitTest(get(), callback);
}

/**
 * Set the shape of a transparent window.
 *
 * This sets the alpha channel of a transparent window and any fully transparent
 * areas are also transparent to mouse clicks. If you are using something
 * besides the SDL render API, then you are responsible for drawing the alpha
 * channel of the window to match the shape alpha channel to get consistent
 * cross-platform results.
 *
 * The shape is copied inside this function, so you can free it afterwards. If
 * your shape surface changes, you should call SetWindowShape() again to update
 * the window. This is an expensive operation, so should be done sparingly.
 *
 * The window must have been created with the WINDOW_TRANSPARENT flag.
 *
 * @param window the window.
 * @param shape the surface representing the shape of the window, or nullptr to
 *              remove any current shape.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void SetWindowShape(WindowRef window, SurfaceRef shape)
{
  CheckError(SDL_SetWindowShape(window, shape));
}

inline void WindowBase::SetShape(SurfaceRef shape)
{
  SDL::SetWindowShape(get(), shape);
}

/**
 * Request a window to demand attention from the user.
 *
 * @param window the window to be flashed.
 * @param operation the operation to perform.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void FlashWindow(WindowRef window, FlashOperation operation)
{
  CheckError(SDL_FlashWindow(window, operation));
}

inline void WindowBase::Flash(FlashOperation operation)
{
  SDL::FlashWindow(get(), operation);
}

#if SDL_VERSION_ATLEAST(3, 4, 0)

/**
 * Sets the state of the progress bar for the given window’s taskbar icon.
 *
 * @param window the window whose progress state is to be modified.
 * @param state the progress state. `PROGRESS_STATE_NONE` stops displaying the
 *              progress bar.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.4.0.
 */
inline void SetWindowProgressState(WindowRef window, ProgressState state)
{
  CheckError(SDL_SetWindowProgressState(window, state));
}

inline void WindowBase::SetProgressState(ProgressState state)
{
  SDL::SetWindowProgressState(get(), state);
}

/**
 * Get the state of the progress bar for the given window’s taskbar icon.
 *
 * @param window the window to get the current progress state from.
 * @returns the progress state, or `PROGRESS_STATE_INVALID` on failure; call
 *          GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.4.0.
 */
inline ProgressState GetWindowProgressState(WindowRef window)
{
  return SDL_GetWindowProgressState(window);
}

inline ProgressState WindowBase::GetProgressState()
{
  return SDL::GetWindowProgressState(get());
}

/**
 * Sets the value of the progress bar for the given window’s taskbar icon.
 *
 * @param window the window whose progress value is to be modified.
 * @param value the progress value in the range of [0.0f - 1.0f]. If the value
 *              is outside the valid range, it gets clamped.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.4.0.
 */
inline void SetWindowProgressValue(WindowRef window, float value)
{
  CheckError(SDL_SetWindowProgressValue(window, value));
}

inline void WindowBase::SetProgressValue(float value)
{
  SDL::SetWindowProgressValue(get(), value);
}

/**
 * Get the value of the progress bar for the given window’s taskbar icon.
 *
 * @param window the window to get the current progress value from.
 * @returns the progress value in the range of [0.0f - 1.0f], or -1.0f on
 *          failure; call GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.4.0.
 */
inline float GetWindowProgressValue(WindowRef window)
{
  return SDL_GetWindowProgressValue(window);
}

inline float WindowBase::GetProgressValue()
{
  return SDL::GetWindowProgressValue(get());
}

#endif // SDL_VERSION_ATLEAST(3, 4, 0)

/**
 * Destroy a window.
 *
 * Any child windows owned by the window will be recursively destroyed as well.
 *
 * Note that on some platforms, the visible window may not actually be removed
 * from the screen until the SDL event loop is pumped again, even though the
 * Window is no longer valid after this call.
 *
 * @param window the window to destroy.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa CreatePopupWindow
 * @sa CreateWindow
 * @sa CreateWindowWithProperties
 */
inline void DestroyWindow(WindowRaw window) { SDL_DestroyWindow(window); }

inline void WindowBase::Destroy() { DestroyWindow(release()); }

/**
 * Check whether the screensaver is currently enabled.
 *
 * The screensaver is disabled by default.
 *
 * The default can also be changed using `SDL_HINT_VIDEO_ALLOW_SCREENSAVER`.
 *
 * @returns true if the screensaver is enabled, false if it is disabled.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa DisableScreenSaver
 * @sa EnableScreenSaver
 */
inline bool ScreenSaverEnabled() { return SDL_ScreenSaverEnabled(); }

/**
 * Allow the screen to be blanked by a screen saver.
 *
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa DisableScreenSaver
 * @sa ScreenSaverEnabled
 */
inline void EnableScreenSaver() { CheckError(SDL_EnableScreenSaver()); }

/**
 * Prevent the screen from being blanked by a screen saver.
 *
 * If you disable the screensaver, it is automatically re-enabled when SDL
 * quits.
 *
 * The screensaver is disabled by default, but this may by changed by
 * SDL_HINT_VIDEO_ALLOW_SCREENSAVER.
 *
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa EnableScreenSaver
 * @sa ScreenSaverEnabled
 */
inline void DisableScreenSaver() { CheckError(SDL_DisableScreenSaver()); }

/**
 * Dynamically load an OpenGL library.
 *
 * This should be done after initializing the video driver, but before creating
 * any OpenGL windows. If no OpenGL library is loaded, the default library will
 * be loaded upon creation of the first OpenGL window.
 *
 * If you do this, you need to retrieve all of the GL functions used in your
 * program from the dynamic library using GL_GetProcAddress().
 *
 * @param path the platform dependent OpenGL library name, or nullptr to open
 *             the default OpenGL library.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_GetProcAddress
 * @sa GL_UnloadLibrary
 */
inline void GL_LoadLibrary(StringParam path)
{
  CheckError(SDL_GL_LoadLibrary(path));
}

/**
 * Get an OpenGL function by name.
 *
 * If the GL library is loaded at runtime with GL_LoadLibrary(), then all GL
 * functions must be retrieved this way. Usually this is used to retrieve
 * function pointers to OpenGL extensions.
 *
 * There are some quirks to looking up OpenGL functions that require some extra
 * care from the application. If you code carefully, you can handle these quirks
 * without any platform-specific code, though:
 *
 * - On Windows, function pointers are specific to the current GL context; this
 *   means you need to have created a GL context and made it current before
 *   calling GL_GetProcAddress(). If you recreate your context or create a
 *   second context, you should assume that any existing function pointers
 *   aren't valid to use with it. This is (currently) a Windows-specific
 *   limitation, and in practice lots of drivers don't suffer this limitation,
 *   but it is still the way the wgl API is documented to work and you should
 *   expect crashes if you don't respect it. Store a copy of the function
 *   pointers that comes and goes with context lifespan.
 * - On X11, function pointers returned by this function are valid for any
 *   context, and can even be looked up before a context is created at all. This
 *   means that, for at least some common OpenGL implementations, if you look up
 *   a function that doesn't exist, you'll get a non-nullptr result that is
 *   _NOT_ safe to call. You must always make sure the function is actually
 *   available for a given GL context before calling it, by checking for the
 *   existence of the appropriate extension with GL_ExtensionSupported(), or
 *   verifying that the version of OpenGL you're using offers the function as
 *   core functionality.
 * - Some OpenGL drivers, on all platforms, *will* return nullptr if a function
 *   isn't supported, but you can't count on this behavior. Check for extensions
 *   you use, and if you get a nullptr anyway, act as if that extension wasn't
 *   available. This is probably a bug in the driver, but you can code
 *   defensively for this scenario anyhow.
 * - Just because you're on Linux/Unix, don't assume you'll be using X11.
 *   Next-gen display servers are waiting to replace it, and may or may not make
 *   the same promises about function pointers.
 * - OpenGL function pointers must be declared `APIENTRY` as in the example
 *   code. This will ensure the proper calling convention is followed on
 *   platforms where this matters (Win32) thereby avoiding stack corruption.
 *
 * @param proc the name of an OpenGL function.
 * @returns a pointer to the named OpenGL function. The returned pointer should
 *          be cast to the appropriate function signature.
 *
 * @threadsafety It is safe to call this function from any thread (as long as a
 *               unique GL context was made current for that thread).
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_ExtensionSupported
 * @sa GL_LoadLibrary
 * @sa GL_UnloadLibrary
 */
inline FunctionPointer GL_GetProcAddress(StringParam proc)
{
  return SDL_GL_GetProcAddress(proc);
}

/**
 * Get an EGL library function by name.
 *
 * If an EGL library is loaded, this function allows applications to get entry
 * points for EGL functions. This is useful to provide to an EGL API and
 * extension loader.
 *
 * @param proc the name of an EGL function.
 * @returns a pointer to the named EGL function. The returned pointer should be
 *          cast to the appropriate function signature.
 *
 * @threadsafety It is safe to call this function from any thread (as long as a
 *               unique GL context was made current for that thread).
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa EGL_GetCurrentDisplay
 */
inline FunctionPointer EGL_GetProcAddress(StringParam proc)
{
  return SDL_EGL_GetProcAddress(proc);
}

/**
 * Unload the OpenGL library previously loaded by GL_LoadLibrary().
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_LoadLibrary
 */
inline void GL_UnloadLibrary() { SDL_GL_UnloadLibrary(); }

/**
 * Check if an OpenGL extension is supported for the current context.
 *
 * This function operates on the current GL context; you must have created a
 * context and it must be current before calling this function. Do not assume
 * that all contexts you create will have the same set of extensions available,
 * or that recreating an existing context will offer the same extensions again.
 *
 * While it's probably not a massive overhead, this function is not an O(1)
 * operation. Check the extensions you care about after creating the GL context
 * and save that information somewhere instead of calling the function every
 * time you need to know.
 *
 * @param extension the name of the extension to check.
 * @returns true if the extension is supported, false otherwise.
 *
 * @threadsafety It is safe to call this function from any thread (as long as a
 *               unique GL context was made current for that thread).
 *
 * @since This function is available since SDL 3.2.0.
 */
inline bool GL_ExtensionSupported(StringParam extension)
{
  return SDL_GL_ExtensionSupported(extension);
}

/**
 * Reset all previously set OpenGL context attributes to their default values.
 *
 * SDL's GL attributes are global state, and while you can use related functions
 * from any thread, you should only use them to prepare a single GL context at a
 * time.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_GetAttribute
 * @sa GL_SetAttribute
 */
inline void GL_ResetAttributes() { SDL_GL_ResetAttributes(); }

/**
 * Set an OpenGL window attribute before context creation.
 *
 * This function sets the OpenGL attribute `attr` to `value`. The requested
 * attributes should be set before creating an OpenGL context. You should use
 * GL_GetAttribute() to check the values after creating the OpenGL context,
 * since the values obtained can differ from the requested ones.
 *
 * SDL's GL attributes are global state, and while you can use related functions
 * from any thread, you should only use them to prepare a single GL context at a
 * time.
 *
 * @param attr an enum value specifying the OpenGL attribute to set.
 * @param value the desired value for the attribute.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_CreateContext
 * @sa GL_GetAttribute
 * @sa GL_ResetAttributes
 */
inline void GL_SetAttribute(GLAttr attr, int value)
{
  CheckError(SDL_GL_SetAttribute(attr, value));
}

/**
 * Get the actual value for an attribute from the current context.
 *
 * SDL's GL attributes are global state, and while you can use related functions
 * from any thread, you should only use them to prepare a single GL context at a
 * time.
 *
 * @param attr the OpenGL attribute to query.
 * @param value a pointer filled in with the current value of `attr`.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_ResetAttributes
 * @sa GL_SetAttribute
 */
inline void GL_GetAttribute(GLAttr attr, int* value)
{
  CheckError(SDL_GL_GetAttribute(attr, value));
}

/**
 * Create an OpenGL context for an OpenGL window, and make it current.
 *
 * The OpenGL context will be created with the current states set through
 * GL_SetAttribute().
 *
 * The Window specified must have been created with the WINDOW_OPENGL flag, or
 * context creation will fail.
 *
 * Windows users new to OpenGL should note that, for historical reasons, GL
 * functions added after OpenGL version 1.1 are not available by default. Those
 * functions must be loaded at run-time, either with an OpenGL
 * extension-handling library or with GL_GetProcAddress() and its related
 * functions.
 *
 * GLContext is opaque to the application.
 *
 * @param window the window to associate with the context.
 * @returns the OpenGL context associated with `window` or nullptr on failure;
 *          call GetError() for more information.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_DestroyContext
 * @sa GL_MakeCurrent
 */
inline GLContext GL_CreateContext(WindowRef window)
{
  return GLContext(window);
}

inline GLContext WindowBase::CreateGLContext() { return GLContext(get()); }

inline GLContext::GLContext(WindowRef window)
  : GLContext(SDL_GL_CreateContext(window))
{
}

/**
 * Set the currently-active OpenGL context.
 *
 * This function makes a GL context "current," in all the ways that term implies
 * in OpenGL.
 *
 * This is a per-thread state that specifies what context future calls into
 * OpenGL will operate on. Beyond context creation work, you must have a current
 * context for the thread before attempting to use OpenGL in any way.
 *
 * The context must have been created with a compatible window.
 *
 * @param window the window to associate with the context.
 * @param context the OpenGL context to associate with the window.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread (as long as a
 *               unique GL context was created for that thread).
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_CreateContext
 */
inline void GL_MakeCurrent(WindowRef window, GLContext context)
{
  CheckError(SDL_GL_MakeCurrent(window, context));
}

inline void WindowBase::MakeCurrent(GLContext context)
{
  SDL::GL_MakeCurrent(get(), context);
}

inline void GLContext::MakeCurrent(WindowRef window)
{
  GL_MakeCurrent(window, get());
}

/**
 * Get the currently active OpenGL window.
 *
 * @returns the currently active OpenGL window on success.
 *
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline WindowRef GL_GetCurrentWindow()
{
  return CheckError(SDL_GL_GetCurrentWindow());
}

/**
 * Get the currently active OpenGL context.
 *
 * @returns the currently active OpenGL context or nullptr on failure; call
 *          GetError() for more information.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_MakeCurrent
 */
inline GLContext GL_GetCurrentContext() { return SDL_GL_GetCurrentContext(); }

/**
 * Get the currently active EGL display.
 *
 * @returns the currently active EGL display or nullptr on failure; call
 *          GetError() for more information.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline EGLDisplay EGL_GetCurrentDisplay()
{
  return SDL_EGL_GetCurrentDisplay();
}

/**
 * Get the currently active EGL config.
 *
 * @returns the currently active EGL config or nullptr on failure; call
 *          GetError() for more information.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline EGLConfig EGL_GetCurrentConfig() { return SDL_EGL_GetCurrentConfig(); }

/**
 * Get the EGL surface associated with the window.
 *
 * This operates on the current GL context for the calling thread.
 *
 * @param window the window to query.
 * @returns the EGLSurface pointer associated with the window, or nullptr on
 *          failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline EGLSurface EGL_GetWindowSurface(WindowRef window)
{
  return SDL_EGL_GetWindowSurface(window);
}

inline EGLSurface WindowBase::GetEGLSurface()
{
  return SDL::EGL_GetWindowSurface(get());
}

/**
 * Sets the callbacks for defining custom EGLAttrib arrays for EGL
 * initialization.
 *
 * Callbacks that aren't needed can be set to nullptr.
 *
 * NOTE: These callback pointers will be reset after GL_ResetAttributes.
 *
 * Note that this is global state, and while you can use related functions from
 * any thread, you should only use them to prepare a single GL context at a
 * time.
 *
 * @param platformAttribCallback callback for attributes to pass to
 *                               eglGetPlatformDisplay. May be nullptr.
 * @param surfaceAttribCallback callback for attributes to pass to
 *                              eglCreateSurface. May be nullptr.
 * @param contextAttribCallback callback for attributes to pass to
 *                              eglCreateContext. May be nullptr.
 * @param userdata a pointer that is passed to the callbacks.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void EGL_SetAttributeCallbacks(
  EGLAttribArrayCallback platformAttribCallback,
  EGLIntArrayCallback surfaceAttribCallback,
  EGLIntArrayCallback contextAttribCallback,
  void* userdata)
{
  SDL_EGL_SetAttributeCallbacks(platformAttribCallback,
                                surfaceAttribCallback,
                                contextAttribCallback,
                                userdata);
}

/**
 * Set the swap interval for the current OpenGL context.
 *
 * Some systems allow specifying -1 for the interval, to enable adaptive vsync.
 * Adaptive vsync works the same as vsync, but if you've already missed the
 * vertical retrace for a given frame, it swaps buffers immediately, which might
 * be less jarring for the user during occasional framerate drops. If an
 * application requests adaptive vsync and the system does not support it, this
 * function will fail and return false. In such a case, you should probably
 * retry the call with 1 for the interval.
 *
 * Adaptive vsync is implemented for some glX drivers with
 * GLX_EXT_swap_control_tear, and for some Windows drivers with
 * WGL_EXT_swap_control_tear.
 *
 * Read more on the Khronos wiki:
 * https://www.khronos.org/opengl/wiki/Swap_Interval#Adaptive_Vsync
 *
 * @param interval 0 for immediate updates, 1 for updates synchronized with the
 *                 vertical retrace, -1 for adaptive vsync.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread (as long as a
 *               unique GL context was made current for that thread).
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_GetSwapInterval
 */
inline void GL_SetSwapInterval(int interval)
{
  CheckError(SDL_GL_SetSwapInterval(interval));
}

/**
 * Get the swap interval for the current OpenGL context.
 *
 * If the system can't determine the swap interval, or there isn't a valid
 * current context, this function will set *interval to 0 as a safe default.
 *
 * @param interval output interval value. 0 if there is no vertical retrace
 *                 synchronization, 1 if the buffer swap is synchronized with
 *                 the vertical retrace, and -1 if late swaps happen immediately
 *                 instead of waiting for the next retrace.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread (as long as a
 *               unique GL context was made current for that thread).
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_SetSwapInterval
 */
inline void GL_GetSwapInterval(int* interval)
{
  CheckError(SDL_GL_GetSwapInterval(interval));
}

/**
 * Update a window with OpenGL rendering.
 *
 * This is used with double-buffered OpenGL contexts, which are the default.
 *
 * On macOS, make sure you bind 0 to the draw framebuffer before swapping the
 * window, otherwise nothing will happen. If you aren't using
 * glBindFramebuffer(), this is the default and you won't have to do anything
 * extra.
 *
 * @param window the window to change.
 * @throws Error on failure.
 *
 * @threadsafety This function should only be called on the main thread.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline void GL_SwapWindow(WindowRef window)
{
  CheckError(SDL_GL_SwapWindow(window));
}

inline void WindowBase::GL_Swap() { SDL::GL_SwapWindow(get()); }

/**
 * Delete an OpenGL context.
 *
 * @param context the OpenGL context to be deleted.
 * @throws Error on failure.
 *
 * @threadsafety It is safe to call this function from any thread.
 *
 * @since This function is available since SDL 3.2.0.
 *
 * @sa GL_CreateContext
 */
inline void GL_DestroyContext(GLContextRaw context)
{
  CheckError(SDL_GL_DestroyContext(context));
}

inline void GLContext::Destroy() { GL_DestroyContext(release()); }

/// @}

} // namespace SDL

#endif /* SDL3PP_VIDEO_H_ */
