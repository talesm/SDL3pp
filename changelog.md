# Changelog

## Version 0.12.2

Small update with bugfix, in anticipation to soon to be released SDL 3.6.0

- [Fix macro SDL3PP_VERSION](https://github.com/talesm/SDL3pp/issues/85);
- Add input examples:
  - 01-joystick-polling;
  - 02-joystick-events;
  - 03-gamepad-polling;
  - 04-gamepad-events;
- Make example naming uniform and in the same format as SDL3's, with dashes `-`
  instead of underscores `_`;

## Version 0.12.1

Small update with bugfixes and bumping SDL version.

- Upgrade SDL to 3.4.22;
- Upgrade SDL_image to 3.4.10;
- Upgrade SDL_mixer to 3.2.6;
- Fixed bug with Sint64 for Linux;
- Fixed bug for GetEventDescription not resizing string properly;

## Version 0.12.0

This breaks compatibility by removing implicit Scancode and Keycode string
constructors.

This also removes `closeui` error prone parameter, replaced by a auxiliary
IOStreamParam, that keeps a `closeui` parameter, but automatically deduces it
for most cases.

The complete list of changes:

- Upgrade SDL to 3.4.20;
- Remove amalgamation targets from build and from README;
- **Breaking change:** Make string based ctors for Scancode && Keycode explicit;
- Fix dependency include for std::vector  
  ([Issue](https://github.com/talesm/SDL3pp/issues/81))
- **Breaking change:** Remove misleading *autoclose* parameters
  ([Issue](https://github.com/talesm/SDL3pp/issues/79)):
  - LoadFile_IO;
  - SaveFile_IO;
  - LoadBMP_IO;
  - LoadTrustedPNG_IO;
  - SaveBMP_IO;
  - SaveTrustedPNG_IO;
  - LoadSurface_IO;
  - LoadSurfaceTyped_IO;
  - LoadTexture_IO;
  - LoadTextureTyped_IO;
  - LoadGPUTexture_IO;
  - LoadGPUTextureTyped_IO;
  - LoadPNG_IO;
  - SaveTyped_IO;
  - SaveAVIF_IO;
  - SaveCUR_IO;
  - SaveGIF_IO;
  - SaveICO_IO;
  - SaveJPG_IO;
  - SavePNG_IO;
  - SaveTGA_IO;
  - SaveWEBP_IO;
  - LoadAnimation_IO;
  - LoadAnimationTyped_IO;
  - SaveAnimationTyped_IO;
  - SaveANIAnimation_IO;
  - SaveAPNGAnimation_IO;
  - SaveAVIFAnimation_IO;
  - SaveGIFAnimation_IO;
  - SaveWEBPAnimation_IO;
  - CreateAnimationEncoder_IO;
  - CreateAnimationDecoder_IO;
  - LoadWAV_IO;
  - LoadAudio_IO;
  - LoadRawAudio_IO;
  - SetTrackIOStream;
  - SetTrackRawIOStream;
  - CreateAudioDecoder_IO;
  - OpenFontIO;
  - AddGamepadMappingsFromIO;
- `LoadRawAudioNoCopy()` remove free_when_done defaults to false;

## Version 0.11.5

Upgrade base libraries and include new headers only distribution.

From now on the headers only distribution will replace the old and amalgamation,
since we could never actually amalgamate into a single file anyway (we currently
have 3!). This version already replaces the mentions of amalgamation from the
README by the headers only, but still provides it an amalgamation version in the
downloads.

- Upgrade SDL to 3.4.18;
- Upgrade SDL_image to 3.4.8;
- Add new headers only distribution.

## Version 0.11.4

Improvements over Properties, constexpr wrappers around SDL_time macros and fix
regression when multiplying Point by float.

- Upgrade SDL to 3.4.16;
- Upgrade SDL_image to 3.4.6;
- Fix fallback definitions for SavePNG and SavePNG_IO reachable only when
  SDL3_image is not found;
- Improvements over Properties:
  - Create PropertyProxy.As to be explicit over casting;
  - Create prop_cast<> to be explicit over casting;
- Wrap SDL_timer conversion macros:
  - SDL_MS_PER_SECOND is constexpr constant;
  - SDL_US_PER_SECOND is constexpr constant;
  - SDL_NS_PER_SECOND is constexpr constant;
  - SDL_NS_PER_MS is constexpr constant;
  - SDL_NS_PER_US is constexpr constant;
  - SDL_SECONDS_TO_NS has int resulting version SecondsToNs;
  - SDL_NS_TO_SECONDS has int resulting version MsToSeconds;
  - SDL_MS_TO_NS is constexpr function;
  - SDL_NS_TO_MS is constexpr function;
  - SDL_US_TO_NS is constexpr function;
  - SDL_NS_TO_US is constexpr function;
- Fix compatibility break when multiplying float by Point and now correctly
  convert them to FPoint.

## Version 0.11.3

General ergonomics improvement over Properties and simplification of
StringParam.

On Properties this meant adding container-like facilities to it such as
initializer-list constructor, operator[], generic prop.Set() so you don't need
choose type if you don't want to and a proxy returned prop.Get() so you can
convert the result as appropriated. Finally, it has an iterator and can be used
in iterate-for:

```cpp
// Initializer-list:
SDL::Properties props{{"foo", "bar"}, {"baz", 42}, {"another", true}};

// These are equivalent and all result in "bar"
// The variable's type could also be a std::string or std::string_view
const char *s1 = props["foo"];
const char *s2 = props.Get("foo");
const char *s3 = props.GetStringProperty("foo");

// These are equivalent and all result in 42
Sint64 int1 = props["bar"];
Sint64 int2 = props.Get("bar");
Sint64 int3 = props.GetNumberProperty("bar");

// These are equivalent and all result in "42", SDL handles the conversion.
const char *intString1 = props["bar"];
const char *intString2 = props.Get("bar");
const char *intString3 = props.GetNumberProperty("bar");

// These all set a name to an string
props["sProp"] = "string!";
props.Set("sProp", "string!");
props.SetStringProperty("sProp", "string!");

// These all set a name to an unsigned integer
props["nProp"] = 1000;
props.Set("nProp", 1000);
props.SetNumberProperty("nProp", 1000);

// It is possible to iterate too.
for (auto proxy: props) {
  // GetType also works with results of props[] and props.Get()
  if (proxy.GetType() == SDL::PROPERTY_TYPE_POINTER) {
    // GetName also works with results of props[] and props.Get()
    SDL::Log("{} = [pointer]", proxy.GetName());
  } else {
    SDL::Log("{} = {}", proxy.GetName(), std::string_view(proxy));
  }
}
// The order is **not** deterministic, but should print something like the following:
// foo = bar
// baz = 42
// another = true
// sProp = string!
// nProp = 1000

```

- Update SDL_mixer to 3.2.4;
- Improvements over Properties:
  - Add PropertiesRef.Set();
  - Get*Property are const;
  - Add PropertiesRef.Get();
  - Add a constructor to Properties similar to std::map initializer list;
  - Add operator[] to Properties;
  - Add begin and end to Properties;
- Improve and simplify StringParam:
  - Totally non-owning, no allocations made using it with const char* or
    std::string;
  - Now it is copyable and even trivially, so `std::move(strParam)` is no longer
    necessary;
  - constexpr constructor for `const char*`;
  - its `c_str()` is also constexpr now, so basic use should have no extra costs
    and be easier to optimize;
  - However string_view might cause allocation, if it does not have a
    null-terminator. I think better safe than sorry still;
- Fix defaults on SDL3pp_dialog.h to nullptr when applicable;
- Disambiguate overloads for ShowSaveFileDialog(), ShowOpenFolderDialog();

## Version 0.11.2

Upgrade base SDL version to 3.4.10, release SDL3_net bindings (3.2.0) and add a
few missing standalone function related to keyboard and Time.

- Update SDL to 3.4.10
- Update SDL_net to 3.2.0
- Create free functions for Keycode and Scancode methods;
- Create free functions for Time related functions;
- Standardize the time unit types usage:
  - Milliseconds as alias to std::chrono::milliseconds;
  - Nanoseconds as alias to std::chrono::nanoseconds;

## Version 0.11.1

Simplify and refactor resource system.

Breaking changes:

- Remove old entry point (break compat);
- Properties::Create is now a constructor;
- Refactor resource to become less hack-y (probably breaking compat):
  - Create new ResourceBase and make ResourceOwned derive from it;
    - It has the constructors to nullptr (default) and constructor from Raw;
    - Everything is trivial;
    - Dtor is trivial, but protected
  - Move all methods to ResourceBase, except constructors;
  - Create ResourceBaseT absorbs common functionality from new ResourceBase
  - New ResourceRef is derived explicitly from ResourceBase:
    - Can be also constructed from Any const ResourceBase &;
    - Can be converted to raw resource;
  - New ResourceRefT becomes template to new ResourceRef
- Rename StartTextInput overload with properties to
  StartTextInputWithProperties;
- Rename Borrow() to borrow();
- Make TextEngine behave as ResourceBase:
  - Remove TextEngineBase::Destroy();
  - Remove restrictions on copy;
  - Make TextEngineRef based on ResourceRefT;
- Remove pair returning overload of CreateWindowAndRenderer()
- Remove Window constructor overload for CreateWindowAndRenderer()

Non-breaking changes

- Document refers to free functions instead of method versions;
- Fix ObjectRef(nullptr).
- Add standalone functions for window related methods defined in different
  files:
  - StartTextInput();
  - StartTextInputWithProperties();
  - TextInputActive();
  - StopTextInput();
  - ClearComposition();
  - SetTextInputArea();
  - GetTextInputArea();
  - ScreenKeyboardShown
  - WarpMouseInWindow();
  - SetWindowRelativeMouseMode();
  - GetWindowRelativeMouseMode();
  - GetRenderer();
- TextEngineRef now has access to its methods;

## Version 0.11.0

** Retired due oversight on CreateWindowAndRenderer, use 0.11.1 above.

## Version 0.10.2

Improve ergonomics on SDL::Rect and related structs. Also add experimental
SDL3_net support.

- Add missing wrapper for MIX_PROP_PLAY_START_ORDER_NUMBER (this was added on
  SDL_mixer 3.2.2);
- Add experimental support for SDL3_net;
- Improve SDL3pp_rect.h:
  - Single argument constructor for both (F)Point;
  - Fix (F)Rect constructor from 2 (F)Points;
  - Multiply, Module, Division between 2 Point;
  - Multiply, Division between 2 FPoint;
  - Implicit convert Point to FPoint;
  - Explicit convert FPoint to Point and FRect to Rect;
  - (F)Rect have \[GS]etPosition and SetSize;
  - (F)Rect have position() and size(), that returns reference.

## Version 0.10.1

This release have the new SDL3PP_MAIN_USE_CLASS_CALLBACKS entry point mechanism.

You have to define it before include `SDL3pp_main.h` in order to work, then
define the
[SDL_AppCreate()](https://talesm.github.io/SDL3pp/group__CategoryMain.html#gad95d47a69e69c5f110f0c3d6d79d0e9f)
callback, returning a
[AppInterface](https://talesm.github.io/SDL3pp/structSDL_1_1AppInterface.html)
pointer. You should create a class derived from AppInterface and add your
desired behavior there. An example would be:

```cpp
#define SDL3PP_MAIN_USE_CLASS_CALLBACKS
#include <SDL3pp/SDL3pp_main.h>
#include <SDL3pp/SDL3pp.h>

class Main: public SDL::AppInterface {
  /// Game logic
}

SDL::AppInterface *SDL_AppCreate(int argc, char *argv[]) {
  return new Main(/* ... */);
}
```

- Create new SDL3PP_MAIN_USE_CLASS_CALLBACKS class entry point system that is
  inheritance based;
- Create macros to make easier to migrate to new inheritance based class entry:
  - If SDL3PP_MAIN_USE_CLASS_CALLBACKS is defined, SDL3PP_DEFINE_CALLBACKS() now
    defines SDL_AppCreate() for you;
  - Alternatively, SDL3PP_DEFINE_CLASS_CALLBACKS() defines the SDL_AppCreate(),
    sets up meta-data and calls SDL::Init() for you;
- Migrate examples to new class entry point;
- Upgrade SDL_mixer to 3.2.2;
- Fix leak on TextureSurfaceLock::reset()

## Version 0.10.0

Reorganize properties wrapping.

- Move Properties prefixed by _CREATE to their own sub-namespace:
  - SDL3pp_gpu.h;
  - SDL3pp_image.h;
  - SDL3pp_process.h;
  - SDL3pp_render.h;
  - SDL3pp_thread.h;
  - SDL3pp_ttf.h;
  - SDL3pp_video.h;
- Rename prop::process to prop::Process;
- Rename prop::thread to prop::Thread;
- (SDL3pp_image) Rename prop::Metadata to prop::AnimationDecoder::Metadata;
- (SDL3pp_mixer) Rename prop::MixMetadata to prop::Audio::Metadata;
- Bump SDL_image to 3.4.4;

## Version 0.9.4

Bump SDL3 version to 3.4.8.

## Version 0.9.3

Minor bugfix for CreateMixerDevice signature.

## Version 0.9.2

Minor addition of missing functions and grouping common resource functionality
in template classes.

- Add missing tray free functions when previously had only methods:
  - SetTrayEntryCallback with TrayCB callback;
  - AppendTrayEntry;
- Add TrayEntry constructor;
- Remove `Renderer(Window)` constructor, make second parameter of
  `Renderer(Window, StringParam)` nullptr instead;
- Docs improvements:
  - Add namespace tab;
  - Document namespace `prop`;
  - Document namespace `prop::AudioStream`;
  - Document namespace `prop::Display`;
  - Document namespace `prop::FileDialog`;
  - Document namespace `prop::GamepadCap`;
  - Document namespace `prop::GPU*`;
  - Document namespace `prop::Hidapi`;
  - Document namespace `prop::IOStream`;
  - Document namespace `prop::JoystickCap`;
  - Document namespace `prop::Process`;
  - Document namespace `prop::Renderer`;
  - Document namespace `prop::Renderer`;
  - Document namespace `prop::Surface`;
  - Document namespace `prop::TextInput`;
  - Document namespace `prop::Thread`;
  - Document namespace `prop::AnimationEncoder`;
  - Document namespace `prop::AnimationDecoder`;
  - Document namespace `prop::Metadata`;
  - Document namespace `prop::Audio`;
  - Document namespace `prop::Mixer`;
  - Document namespace `prop::MixMetadata`;
  - Document namespace `prop::Play`;
  - Document namespace `prop::Font`;
  - Document namespace `prop::GpuFontEngine`;
  - Document namespace `prop::RendererTextEngine`;
- Resource improvements:
  - Create template base class for non-owning (Like TrayEntry);
  - Create template base class for unique owning (Like Window);
  - Create template base class for shared owning (Like Surface);
  - Make ResourceRef template class for all \*Ref;

## Version 0.9.1

Minor update to bump base SDL and SDL_image, besides a few improvements

- Docs improvements:
  - Fix [./docs/DesignNotes.dox](DesignNotes) links;
  - Use interactive SGV graphs;
  - Remove [./docs/constructor-tag.md](constructor tag);
- Add `<=>` operator for Point, FPoint;
- Bump SDL version to 3.4.4;
- Bump SDL_image version to 3.4.2;
- Upgrade doxygen so we can have a nicer theme for generated docs;

## Version 0.9.0

Thanks to @kinderhead we found some cross-compiler compatibility problems caused
by accidentally using gcc specific extensions, specially constexpr being used
where it does not really applies. I worked with him to get it to compile on MSVC
and updated the github actions to build and test to both MSVC and Clang in
addition to GCC we already were testing.

As removing constexpr is kind of a compatibility break, I bumped to 0.9.0 and
included other breaking change in my backlog, the complete list of changes are
bellow:

- Make StringParam differentiate `nullptr` from "";
- On Windows, downloads pre-compiled versions, if possible.
- Disambiguate between SDL_image and SDL's load/save surface functions;
  - Remove wrappers for IMG_LoadBMP_IO, IMG_SaveBMP and IMG_SaveBMP_IO, as they
    just call SDL's version of these;
  - Rename wrapper for SDL_LoadPNG_IO to LoadTrustedPNG_IO;
  - Rename wrapper for SDL_LoadPNG to LoadTrustedPNG;
  - Rename wrapper for SDL_SavePNG_IO to SaveTrustedPNG_IO;
  - Rename wrapper for SDL_SavePNG to SaveTrustedPNG;
- Remove Surface::Load\* functions:
  - Remove Surface::LoadBMP_IO(), use freestanding LoadBMP_IO() instead;
  - Remove Surface::LoadBMP(), use freestanding LoadBMP() instead;
  - Remove Surface::LoadPNG_IO(), use freestanding LoadPNG_IO() instead;
  - Remove Surface::LoadPNG(), use freestanding LoadPNG() instead;
- Create Surface::Save();
- Wrap TTF_OpenFontIO to just OpenFontIO, instead of overloading with OpenFont;
- TTF_PROP_FONT_CREATE_EXISTING_FONT is now wrapped by CREATE_EXISTING_FONT
  (removed the misleading `_PONTER` prefix);
- Fix bug preventing compilation on VisualStudio
  - Use of gnu extension `?:`;
  - Use of invalid constexpr;
- Fix Thread ctor for wrapped functions;
- Added CI tests for linux/Clang and Windows/MSVC;
- Remove src/generated/ from version control;
- Warnings fixes:
  - operator-> const for resources;
  - Fix Camera::AcquireCameraFrame;
  - Add SDL_assert on all narrowing due to different between std and SDL size
    types width;
  - Don't default shared resources' copy assignment operators;
  - Remove copy assignment operators on non-copyable resources;
  - Remove copy constructors on non-copyable resources;
  - Simplify scoped resources constructors and assignment operators;
  - Fix several minor warnings;
- Properly encapsulate Param and ConstParam legacy:
  - Create template for ConstParam;
  - Create template for legacy Param;
  - Make value private and rename to m_resource.
- Documentation to refer to free functions instead of ctors whenever possible;

## Version 0.8.1

Small bugs related shared resource copying and locking.

- Fix bug on copying Surface to SurfaceRef;
- Fix bug on copying SurfaceRef to Surface;
- SurfaceLock use Surface instead of SurfaceRef.

## Version 0.8.0

This versions simplifies the handling of resource classes, reducing the number
of auxiliary classes needed. It also wraps the SDL_mixer API.

- Merge \*Ref with \*Param resource classes into a single class:
  - Make \*Ref always non-owning
  - Replace \*Param with \*Ref;
  - Remove \*Param;
  - Rename \*ConstRef to \*ConstParam
- Wrap SDL_mixer;
- Remove overloading of `*_IO` variants:
  - SDL::LoadWAV_IO();
  - SDL::LoadFile_IO();
  - SDL::SaveFile_IO();
  - SDL::LoadAVIF_IO
  - SDL::LoadBMP_IO
  - SDL::LoadICO_IO
  - SDL::LoadCUR_IO
  - SDL::LoadGIF_IO
  - SDL::LoadJPG_IO
  - SDL::LoadJXL_IO
  - SDL::LoadLBM_IO
  - SDL::LoadPCX_IO
  - SDL::LoadPNG_IO
  - SDL::LoadPNM_IO
  - SDL::LoadSVG_IO
  - SDL::LoadQOI_IO
  - SDL::LoadTGA_IO
  - SDL::LoadTIF_IO
  - SDL::LoadXCF_IO
  - SDL::LoadXPM_IO
  - SDL::LoadXV_IO
  - SDL::LoadWEBP_IO
  - SDL::LoadSizedSVG_IO
- Error handling fixes:
  - SDL::GetClipboardMimeTypes();
  - SDL::GetGamepadMappings();
  - SDL::GetGamepadJoystick();
  - SDL::AcquireGPUCommandBuffer();
  - SDL::MapGPUTransferBuffer();
  - SDL::SubmitGPUCommandBufferAndAcquireFence();
  - SDL::GetHapticFeatures();
  - SDL::AttachVirtualJoystick();
  - SDL::GetMouseNameForID();
  - SDL::GetPenDeviceType();
  - SDL::GetRendererName();
  - SDL::GetRendererFromTexture();
  - SDL::GetSensorID();
  - SDL::GetAndroidJNIEnv();
  - SDL::GetAndroidActivity();
  - SDL::GetTouchDeviceName();
  - SDL::CreateAnimationEncoder();
  - SDL::CreateAnimationEncoder_IO();
  - SDL::CreateAnimationEncoderWithProperties();
  - SDL::CreateAnimationDecoder();
  - SDL::CreateAnimationDecoder_IO();
  - SDL::CreateAnimationDecoderWithProperties();
  - SDL::GetGlyphImage();
  - SDL::GetGlyphImageForIndex();
- No longer throws:
  - SDL::GetEventFilter();
  - SDL::GetWindowFromEvent();
  - SDL::TryLockMutex();
  - SDL::TryLockRWLockForReading();
  - SDL::TryLockRWLockForReading();
  - SDL::GetRenderMetalLayer();
  - SDL::GetRenderMetalCommandEncoder();
  - SDL::GetWindowParent();
  - SDL::SyncWindow();
  - SDL::EGL_GetWindowSurface();
- Fix warnings for default ctors initializing resources as nullptr;
- Make lock's get() const:
  - AudioStreamLock.get();
  - CameraFrame.get();
  - MixerLock.get();
  - PropertiesLock.get();
  - TextureLock.get();
  - SurfaceLock.get();

## Version 0.7.4

- Add operator[] to SDL::Palette;
- Bump SDL3 compatibility to 3.4.2;

## Version 0.7.3

Fix segfault when copying empty Surface.

## Version 0.7.2

- Fix retrocompatibility error on SDL3pp_image.h's SDL::IsANI();
- Make bundled libs downloaded from URL instead of checking out the entire
  repository;

## Version 0.7.1

Small update to add support to SDL_image 3.4.0 new features.

## Version 0.7.0

The main theme is Lock types being a RAII construct:

- Fix a few build failures on clang (not all yet, unfortunately);
- Clean up generated resource code;
- Fix MemoryBarrierRelease and MemoryBarrierAcquire to use macros;
- Replace all SDL_\* parameters with \*Raw equivalents;
- Fix GetGamepadBindings() return type to use OwnArray;
- Design a RAII workflow to deal with Lock/Unlock patterns present on several
  APIS:
  - AudioStreamLock for SDL_LockAudioStream;
  - CameraFrameLock for SDL_AcquireCameraFrame;
  - JoystickApiLock for SDL_LockJoysticks;
  - PropertiesLock for SDL_LockProperties;
  - SurfaceLock for SDL_LockSurface;
  - TextureLock for SDL_LockTexture;

## Version 0.6.1

Support SDL 3.4.0

## Version 0.6.0

Undo some "smarty" changes.

- Simplify CreateWindowAndRenderer:
  - Add overload CreateWindowAndRenderer that take pointers instead of returning
    pair;
  - Add overload CreateWindowAndRenderer that returns Window;
  - Add overload to Window::Window that creates renderer
- Make free standing version of Random;
- Simplify timer functions:
  - GetTicksMS and GetTicksNS that return integers;
  - Delay overload takes integers type;
  - DelayPrecise overload takes integer type;
  - AddTimer accepting SDL_AddTimer callback;
  - Add MSTimerCallback for millisecond precision callbacks;
  - Rename TimerCallback to NSTimerCallback, to make clear we are using
    Nanoseconds here;
- Merge preview 3.3.x, you should be able to use this with prerelease 3.3.6;

## Version 0.5.8

Quick fix Surface, Texture and Palette copy constructors

## Version 0.5.7

Quick fix build of SDL_ttf against version 3.2.2 and 3.2.0.

- Fix SDL_ttf build;
- Make source from transformation independent from the linked one;

## Version 0.5.6

Fix error ".../docs/Doxyfile not found" when trying to include CMakeLists from
SDL3pp-0.5.5.tar.gz.

## Version 0.5.5

Small fixes.

- Fix error on Texture and Surface constructors when SDL_image not detected;
- Move content back to the root README.md
- Make the doxygen one simpler, removing the the build instructions and
  referring to project's.
- Download "bundled" projects only if "SDL3PP_FORCE_BUNDLED" is ON

## Version 0.5.4

Quick-fix for easier integration with projects

- Replace submodules by ExternalProject;
- Create more lightweight distribution;

## Version 0.5.3

Quick-fix for copy constructor being protected on SDL::Surface.

## Version 0.5.2

Strengthen class types

- Make resource constructors, comparison operators noexcept;
- Make wrapper constructors, comparison operators noexcept;
- Make resource accept std::nullptr_t.

## Version 0.5.1

Fix assignment error for SDL::RendererRef and other resources.

## Version 0.5.0

Reword callback handling.

- Remove hacky and leaky stored callback wrapping, except for the safer
  callOnce, and replace by a more lightweight function wrapper that fit in a
  single pointer;
- Use less error prone unified diffs to patch the API;
- Add macros for wrapper version;

## Version 0.4.2

This a bugfix, that adds the SDL3pp_full.zip and tar.gz to ease the installation
on windows systems.

## Version 0.4.1

This is a minor revision, with wrapper scripts improvements and the addition of
vcpkg packaging support. We also started publishing an amalgamation in a zip, as
we currently have 3 files to download.

## Version 0.4

This version had an overall review of documentation and the scripts that
generate the bindings, which allowed me to fix some function signatures.

On the binding generation side, we replaced the previous two source parsers to a
single new more accurate one. Previously we had one based on doxygen generated
XML which was very precise, but a missed a few functions; and one doing a ad-hoc
parsing of source files, which was very buggy. The new one uses a grammar
library and is way more reliable for our purposes.

We also added a simplified grammar for the documentation blocks, which allowed
to better transform them and fix formatting issues to make them more readable.
This also allowed to fix the signature of a few functions.

- Fix bug (#25) where the calling SDL::ReadAs<>() failed to compile on Clang.
- Convert cppfier scripts to typescript;
- Replace the XML and the adhoc header parser to a single, grammar based one;
  - Removed the `xml` cppfier command and replaced the `parse` with the new one;
- Parsing the documentation blocks content, so we can more accurately detect
  their tags and better format them.
- Add miss-detected functions:
  - SDL_main.h:
    - SDL_RegisterApp() (windows only);
    - SDL_UnregisterApp() (windows only);
  - SDL_gpu.h:
    - SDL_GDKSuspendGPU() (GDK only);
    - SDL_GDKResumeGPU() (GDK only);
- Fix Signature:
  - SDL_stdinc.h:
    - SDL::lltoa
    - SDL::ulltoa
    - SDL::strtoll
    - SDL::strtoull
  - SDL_camera.h:
    - SDL::GetCameraSupportedFormats
  - SDL_gamepad.h
    - SDL::GetGamepadMappings
    - SDL::GetGamepadMappingForGUID
    - SDL::GetGamepadMapping

## Version 0.3.1

This version reviews install script, adds functions as constants for macros and
fix errors with retro-compatibility:

- Make install script (contrib from @brccabral);
- Fix constants not properly guarded by SDL_VERSION_ATLEAST();
- Review macros that could be constexpr function or constant.
  - SDL_audio.h macros turned constexpr constants:
    - SDL_AUDIO_MASK_BITSIZE;
    - SDL_AUDIO_MASK_FLOAT;
    - SDL_AUDIO_MASK_BIG_ENDIAN;
    - SDL_AUDIO_MASK_SIGNED;
  - SDL_render.h macros turned constexpr constants
    - SDL_SOFTWARE_RENDERER;
    - SDL_RENDERER_VSYNC_DISABLED;
    - SDL_RENDERER_VSYNC_ADAPTIVE;
    - SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;
  - SDL_stdinc.h macros turned constexpr constants:
    - SDL_FLT_EPSILON;
    - SDL_ICONV_ERROR;
    - SDL_ICONV_E2BIG;
    - SDL_ICONV_EILSEQ;
    - SDL_ICONV_EINVAL;
  - SDL_stdinc.h macros turned functions:
    - SDL_INIT_INTERFACE (Renamed as InitInterface);
    - SDL_copyp;
    - SDL_iconv_utf8_locale;
    - SDL_iconv_utf8_ucs2;
    - SDL_iconv_utf8_ucs4;
    - SDL_iconv_wchar_utf8;
  - SDL_ttf.h macros turned constexpr constants:
    - TTF_FONT_WEIGHT_THIN;
    - TTF_FONT_WEIGHT_EXTRA_LIGHT;
    - TTF_FONT_WEIGHT_LIGHT;
    - TTF_FONT_WEIGHT_NORMAL;
    - TTF_FONT_WEIGHT_MEDIUM;
    - TTF_FONT_WEIGHT_SEMI_BOLD;
    - TTF_FONT_WEIGHT_BOLD;
    - TTF_FONT_WEIGHT_EXTRA_BOLD;
    - TTF_FONT_WEIGHT_BLACK;
    - TTF_FONT_WEIGHT_EXTRA_BLACK;
  - SDL_video.h macros turned constexpr constants:
    - SDL_WINDOWPOS_UNDEFINED_MASK;
    - SDL_WINDOWPOS_UNDEFINED;
    - SDL_WINDOWPOS_CENTERED_MASK;
    - SDL_WINDOWPOS_CENTERED;
  - SDL_video.h macros turned constexpr functions:
    - SDL_WINDOWPOS_UNDEFINED_DISPLAY;
    - SDL_WINDOWPOS_ISUNDEFINED;
    - SDL_WINDOWPOS_CENTERED_DISPLAY;
    - SDL_WINDOWPOS_ISCENTERED.

## Version 0.3

This version reviews the API and add missing free-standing functions. Also does
a general clean up on the code.

- Remove generated docs from repository
  - use actions to generate and upload;
- Fix comparisons for wrappers (the ones using extending);
- Review older files to ensure class and freestanding functions are in sync;
  - SDL_audio.h
  - SDL_pixels.h
  - SDL_properties.h
  - SDL_rect.h
  - SDL_render.h
  - SDL_surface.h
  - SDL_video.h
  - SDL_image.h
- Review and simplify older transformations:
  - SDL_audio.h
  - SDL_pixels.h
  - SDL_properties.h
  - SDL_rect.h
  - SDL_render.h
  - SDL_surface.h
  - SDL_video.h
  - SDL_image.h

## Version 0.2.1

Small bufix + examples

- Fix camera interface
- Add examples:
  - asyncio;
  - audio;
  - camera

## Version 0.2

This versions wraps all API and simplifies the way resources are handled.

- Simplify resource model, no more confusion of Base, Owner, Shared!
  - The main resource has all methods (eg Surface for SDL_Surface);
  - Resources with refcount will increment it on copy;
  - Resources without refcount have the copy disallowed;
    - a derived type with Ref suffix allows copy, but won't destroy the
      resource;
  - on weak resources, it instead allows copy, but won't destroy the resource;
    - a derived type with Scope suffix does not allow copy and destroy the
      resource;
  - a class Param suffix (like WindowParam) allows taking both wrapped and
    unwrapped resource as parameters seamlessly;
- Wrap both resources and wrappers now have the underlying type aliased with the
  Raw suffix (as in WindowRaw);
- Keep freestanding versions of methods-like functions alongside the class
  function versions;
- Automatically detect struct-like and classify as either resources or wrappers;
  - wrap functions having the struct as first parameter automatically;
  - Wrap structs with methods looking like *Destroy* function as resource;
  - wrap others as wrappers;
- Basic wrapping all missing API.
  - SDL_pen.h
  - SDL_sensor.h
  - SDL_touch.h
  - SDL_vulkan.h
  - SDL_metal.h
  - SDL_camera.h
  - SDL_asyncio.h
  - SDL_joystick.h
  - SDL_gamepad.h
  - SDL_hidapi.h
  - SDL_haptic.h
  - SDL_gpu.h

## Version 0.1

This version is a proof of concept with most used features by this author and
most of the low hanging fruits to wrap to.

- C++ helpers and shims to better express the API intent:
  - Implement
    [resource management](https://talesm.github.io/SDL3pp/group__CategoryObjectWrapper.html);
  - Implement
    [helper](https://talesm.github.io/SDL3pp/classSDL_1_1StringParam.html) to
    transform `std::string`, `std::string_view` into `const char *`;
  - Implement
    [helpers](https://talesm.github.io/SDL3pp/group__CategoryCallbackWrapper.html)
    to use C++ lambdas and function objects as
    [callbacks](https://talesm.github.io/SDL3pp/callback.html) on SDL;
  - Wrap
    [RAII interface to SDL allocated pointers](https://talesm.github.io/SDL3pp/group__CategoryOwnPtr.html)
    returned by some SDL APIs;
  - Implement
    [Optional reference-like type](https://talesm.github.io/SDL3pp/classSDL_1_1OptionalRef.html)
    for simulating an `std::optional<T&>`;
  - Implement
    [span-like type](https://talesm.github.io/SDL3pp/classSDL_1_1SpanRef.html)
    compatible with our empty-derived structs we use to add methods to things
    like SDL_Rect.
- Wrap SDL [categories](https://wiki.libsdl.org/SDL3/APIByCategory):
  - Basics;
  - Video;
  - Event handling:
    - Event handling;
    - Keyboard support, keycodes and scancodes;
    - Mouse support.
  - Audio;
  - Time;
  - File I/O;
    - Filesystem Access;
    - I/O Streams.
  - Platform and CPU Information;
  - Additional Functionality;
- Satellites libraries:
  - SDL_image;
  - SDL_ttf;
