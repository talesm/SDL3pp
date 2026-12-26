/**
 * @file 03-gamepad-polling.cpp
 *
 * Based on SDL3's gamepad-polling.c
 *
 * This example code looks for the current gamepad state once per frame,
 * and draws a visual representation of it. See 01-joystick-polling for the
 * equivalent example code for the lower-level joystick API.
 *
 * This code is public domain. Feel free to use it for any purpose!
 *
 * Joysticks are low-level interfaces: there's something with a bunch of
 * buttons, axes and hats, in no understood order or position. This is
 * a flexible interface, but you'll need to build some sort of configuration
 * UI to let people tell you what button, etc, does what. On top of this
 * interface, SDL offers the "gamepad" API, which works with lots of devices,
 * and knows how to map arbitrary buttons and such to look like an
 * Xbox/PlayStation/etc gamepad. This is easier, and better, for many games,
 * but isn't necessarily a good fit for complex apps and hardware. A flight
 * simulator, a realistic racing game, etc, might want the joystick interface
 * instead of gamepads.
 *
 * SDL can handle multiple joysticks, but for simplicity, this program only
 * deals with the first stick it sees.
 */
#define SDL3PP_MAIN_USE_CLASS_CALLBACKS
#include <SDL3pp/SDL3pp.h>
#include <SDL3pp/SDL3pp_main.h>

using namespace std::literals;

struct Main : SDL::AppInterface
{
  static constexpr SDL::Point windowSz = {640, 480};

  SDL::Window window{
    SDL::CreateWindowAndRenderer("examples/input/gamepad-polling",
                                 windowSz,
                                 0,
                                 nullptr)};
  SDL::RendererRef renderer{window.GetRenderer()};

  /* Textures are pixel data that we upload to the video hardware for fast
     drawing. Lots of 2D engines refer to these as "sprites." We'll do a static
     texture (upload once, draw many times) with data from a bitmap file. */
  SDL::Texture texture{
    renderer,
    std::format("{}../assets/gamepad_front.png", SDL::GetBasePath())};

  SDL::Gamepad gamepad;

  SDL::AppResult Event(const SDL::Event& event) final
  {
    if (event.type == SDL::EVENT_QUIT) return SDL::APP_SUCCESS;
    if (event.type == SDL::EVENT_GAMEPAD_ADDED) {
      if (!gamepad) {
        gamepad = SDL::Gamepad(event.gdevice.which);
        if (!gamepad) {
          SDL::Log("Failed to open gamepad ID {}: {}",
                   event.gdevice.which,
                   SDL::GetError());
        }
      }
    } else if (event.type == SDL::EVENT_GAMEPAD_REMOVED) {
      if (gamepad && gamepad.GetID() == event.gdevice.which) {
        gamepad = nullptr;
      }
    }

    return SDL::APP_CONTINUE;
  }

  SDL::AppResult Iterate() final
  {
    std::string_view text = "Plug in a gamepad, please";

    if (gamepad) text = gamepad.GetName();

    renderer.SetDrawColor(SDL::Color{0xFF, 0xFF, 0xFF, 0xFF});
    renderer.RenderClear();

    /* note that you can get input as events, instead of polling, which is
       better since it won't miss button presses if the system is lagging,
       but often times checking the current state per-frame is good enough,
       and maybe better if you'd rather _drop_ inputs due to lag. */

    if (gamepad) { /* we have a stick opened? */ /* where to draw the buttons */
      static const SDL_FRect buttons[] = {
        {497, 266, 38, 38}, /* SDL_GAMEPAD_BUTTON_SOUTH */
        {550, 217, 38, 38}, /* SDL_GAMEPAD_BUTTON_EAST */
        {445, 221, 38, 38}, /* SDL_GAMEPAD_BUTTON_WEST */
        {499, 173, 38, 38}, /* SDL_GAMEPAD_BUTTON_NORTH */
        {235, 228, 32, 29}, /* SDL_GAMEPAD_BUTTON_BACK */
        {287, 195, 69, 69}, /* SDL_GAMEPAD_BUTTON_GUIDE */
        {377, 228, 32, 29}, /* SDL_GAMEPAD_BUTTON_START */
        {91, 234, 63, 63},  /* SDL_GAMEPAD_BUTTON_LEFT_STICK */
        {381, 354, 63, 63}, /* SDL_GAMEPAD_BUTTON_RIGHT_STICK */
        {74, 73, 102, 29},  /* SDL_GAMEPAD_BUTTON_LEFT_SHOULDER */
        {468, 73, 102, 29}, /* SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER */
        {207, 316, 32, 32}, /* SDL_GAMEPAD_BUTTON_DPAD_UP */
        {207, 384, 32, 32}, /* SDL_GAMEPAD_BUTTON_DPAD_DOWN */
        {173, 351, 32, 32}, /* SDL_GAMEPAD_BUTTON_DPAD_LEFT */
        {242, 351, 32, 32}, /* SDL_GAMEPAD_BUTTON_DPAD_RIGHT */
        {310, 286, 23, 27}, /* SDL_GAMEPAD_BUTTON_MISC1 */
        /* there are other buttons: paddles on the back of the gamepad,
           touchpads, etc, but this is good enough for now. */
      };

      /* draw the gamepad picture to the whole window. */
      renderer.RenderTexture(texture, std::nullopt, std::nullopt);

      /* draw green boxes over buttons that are currently pressed. */
      SDL_SetRenderDrawColor(renderer, 0x00, 0xFF, 0x00, 0xFF); /* green */
      for (int i = 0; i < SDL::arraysize(buttons); i++) {
        if (gamepad.GetButton(static_cast<SDL::GamepadButton>(i))) {
          renderer.RenderFillRect(buttons[i]);
        }
      }

      /* draw axes in blue. */
      renderer.SetDrawColor({0x00, 0x00, 0xFF, 0xFF});

      Uint64 leftthumblast = 0xFFFFFFFF;
      Uint64 rightthumblast = 0xFFFFFFFF;
      Uint64 now = SDL::GetTicksMS();

      /* left stick */
      SDL_Point axis{gamepad.GetAxis(SDL::GAMEPAD_AXIS_LEFTX),
                     gamepad.GetAxis(SDL::GAMEPAD_AXIS_LEFTY)};
      if (SDL::abs(axis.x) > 1000 || SDL::abs(axis.y) > 1000) {
        leftthumblast = now;
      }
      if (now - leftthumblast < 1000) {
        SDL_FRect box{107 + ((axis.x / 32767.0f) * 30.0f),
                      252 + ((axis.y / 32767.0f) * 30.0f),
                      30,
                      30};
        renderer.RenderFillRect(box);
      }

      /* right thumb axis. */
      axis = {gamepad.GetAxis(SDL::GAMEPAD_AXIS_RIGHTX),
              gamepad.GetAxis(SDL::GAMEPAD_AXIS_RIGHTY)};
      if (SDL::abs(axis.x) > 1000 || SDL::abs(axis.y) > 1000) {
        rightthumblast = now;
      }
      if (now - rightthumblast < 1000) {
        SDL_FRect box{397 + ((axis.x / 32767.0f) * 30.0f),
                      370 + ((axis.y / 32767.0f) * 30.0f),
                      30,
                      30};
        renderer.RenderFillRect(box);
      }

      /* left trigger. */
      axis.y = gamepad.GetAxis(SDL::GAMEPAD_AXIS_LEFT_TRIGGER);
      if (axis.y > 1000) {
        /* zero means unpressed, but it might be a little off zero... */
        const float height = ((axis.y / 32767.0f) * 65.0f);
        const SDL::FRect box{127, 1 + (65.0f - height), 37, height};
        renderer.RenderFillRect(box);
      }

      /* right trigger. */
      axis.y = gamepad.GetAxis(SDL::GAMEPAD_AXIS_RIGHT_TRIGGER);
      if (axis.y > 1000) {
        /* zero means unpressed, but it might be a little off zero... */
        const float height = ((axis.y / 32767.0f) * 65.0f);
        const SDL::FRect box{481, 1 + (65.0f - height), 37, height};
        renderer.RenderFillRect(box);
      }
    }

    SDL::FPoint p;
    p.x =
      (windowSz.x - text.size() * SDL::DEBUG_TEXT_FONT_CHARACTER_SIZE) / 2.0f;
    if (gamepad) {
      p.y = windowSz.y - (SDL::DEBUG_TEXT_FONT_CHARACTER_SIZE + 2.f);
    } else {
      p.y = (windowSz.y - SDL::DEBUG_TEXT_FONT_CHARACTER_SIZE) / 2.0f;
    }
    renderer.SetDrawColor(SDL::Color{0x00, 0x00, 0xFF, 0xFF});
    renderer.RenderDebugText(p, text);
    renderer.Present();

    return SDL::APP_CONTINUE;
  }
};

SDL3PP_DEFINE_CLASS_CALLBACKS(Main,
                              SDL::INIT_VIDEO | SDL::INIT_GAMEPAD,
                              "Example Input Gamepad Polling",
                              "1.0",
                              "com.example.input-gamepad-polling")
