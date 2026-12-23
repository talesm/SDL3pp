/**
 * @file 01-joystick-polling.cpp
 *
 * Based on SDL3's joystick-polling.c
 *
 * This example code looks for the current joystick state once per frame,
 * and draws a visual representation of it.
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
    SDL::CreateWindowAndRenderer("examples/input/joystick-polling",
                                 windowSz,
                                 0,
                                 nullptr)};
  SDL::RendererRef renderer{window.GetRenderer()};

  SDL::Joystick joystick;
  SDL::Color colors[64];

  Main()
  {
    for (int i = 0; i < SDL::arraysize(colors); ++i) {
      colors[i].r = SDL::rand(255);
      colors[i].g = SDL::rand(255);
      colors[i].b = SDL::rand(255);
      colors[i].a = 255;
    }
  }

  SDL::AppResult Event(const SDL::Event& ev) final
  {
    if (ev.type == SDL::EVENT_QUIT) return SDL::APP_SUCCESS;
    if (ev.type == SDL::EVENT_JOYSTICK_ADDED) {
      if (!joystick) {
        joystick = SDL::OpenJoystick(ev.jdevice.which);
        if (!joystick) {
          SDL::Log("Failed to open joystick ID {}: {}",
                   ev.jdevice.which,
                   SDL::GetError());
        }
      }
    } else if (ev.type == SDL::EVENT_JOYSTICK_REMOVED) {
      if (joystick && (joystick.GetID() == ev.jdevice.which)) {
        joystick.Close();
      }
    }
    return SDL::APP_CONTINUE;
  }

  SDL::AppResult Iterate() final
  {
    std::string_view text = "Plug in a joystick, please.";
    if (joystick) text = joystick.GetName();

    renderer.SetDrawColor({0, 0, 0, 255});
    renderer.RenderClear();

    /* note that you can get input as events, instead of polling, which is
     better since it won't miss button presses if the system is lagging,
     but often times checking the current state per-frame is good enough,
     and maybe better if you'd rather _drop_ inputs due to lag. */

    if (joystick) {
      const float size = 30.f;

      /* draw axes as bars going across middle of screen. We don't know if it's
       * an X or Y or whatever axis, so we can't do more than this. */
      int total = joystick.GetNumAxes();
      SDL::FPoint p{
        (windowSz.x - (total * size)) / 2.f,
        windowSz.y / 2.f,
      };
      for (int i = 0; i < total; ++i) {
        const SDL::Color& color = colors[i % SDL::arraysize(colors)];
        const float val =
          joystick.GetAxis(i) / 32767.0f; /* make it -1.0f to 1.0f */
        const float dx = p.x + (val * p.x);
        const SDL::FRect dst = {dx, p.y, p.x - SDL::abs(dx), size};
        renderer.SetDrawColor(color);
        renderer.RenderFillRect(dst);
        p.y += size;
      }

      /* draw buttons as blocks across top of window. We only know the button
       * numbers, but not where they are on the device. */
      total = joystick.GetNumButtons();
      p.x = (windowSz.x - (total * size)) / 2.f;
      for (int i = 0; i < total; ++i) {
        const SDL::Color& color = colors[i % SDL::arraysize(colors)];
        const SDL::FRect dst = {p.x, p.y, size, size};
        if (joystick.GetButton(i)) {
          renderer.SetDrawColor(color);
        } else {
          renderer.SetDrawColor({0, 0, 0, 255});
        }
        renderer.RenderFillRect(dst);
        renderer.SetDrawColor({255, 255, 255, 255});
        renderer.RenderRect(dst);
        p.x += size;
      }

      /* draw hats across the bottom of the screen. */
      total = joystick.GetNumHats();
      p.x = (windowSz.x - (total * size)) / 2.f;
      p.y = windowSz.y - size;
      for (int i = 0; i < total; ++i) {
        const SDL::Color& color = colors[i % SDL::arraysize(colors)];
        const float thirdSize = size / 3.f;
        const SDL::FRect cross[] = {{p.x, p.y + thirdSize, size, thirdSize},
                                    {p.x + thirdSize, p.y, thirdSize, size}};
        const Uint8 hat = joystick.GetHat(i);

        renderer.SetDrawColor({90, 90, 90, 255});
        renderer.RenderFillRects(cross);

        renderer.SetDrawColor(color);
        if (hat & SDL::HAT_UP) {
          renderer.RenderFillRect(
            SDL::FRect{p.x + thirdSize, p.y, thirdSize, thirdSize});
        }
        if (hat & SDL::HAT_DOWN) {
          renderer.RenderFillRect(SDL::FRect{
            p.x + thirdSize, p.y + (thirdSize * 2.f), thirdSize, thirdSize});
        }
        if (hat & SDL::HAT_LEFT) {
          renderer.RenderFillRect(
            SDL::FRect{p.x, p.y + thirdSize, thirdSize, thirdSize});
        }
        if (hat & SDL::HAT_RIGHT) {
          renderer.RenderFillRect(SDL::FRect{
            p.x + (thirdSize * 2.f), p.y + thirdSize, thirdSize, thirdSize});
        }
        p.x += size * 2;
      }
    }

    SDL::FPoint p{
      (windowSz.x - (SDL::strlen(text) * SDL::DEBUG_TEXT_FONT_CHARACTER_SIZE)) /
        2.f,
      (windowSz.y - SDL::DEBUG_TEXT_FONT_CHARACTER_SIZE) / 2.f,
    };
    renderer.SetDrawColor({255, 255, 255, 255});
    renderer.RenderDebugText(p, text);
    renderer.Present();

    return SDL::APP_CONTINUE;
  }
};

SDL3PP_DEFINE_CLASS_CALLBACKS(Main,
                              SDL::INIT_VIDEO | SDL::INIT_JOYSTICK,
                              "Example Input Joystick Polling",
                              "1.0",
                              "com.example.input-joystick-polling")
