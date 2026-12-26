/**
 * @file 04-gamepad-events.cpp
 *
 * Based on SDL3's gamepad-events.c
 *
 * This example code looks for gamepad input in the event handler, and
 * reports any changes as a flood of info.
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
 */
#define SDL3PP_MAIN_USE_CLASS_CALLBACKS
#include <list>
#include <SDL3pp/SDL3pp.h>
#include <SDL3pp/SDL3pp_main.h>

using namespace std::literals;
struct EventMessage
{
  std::string str;
  SDL::Color color;
  SDL::Nanoseconds start_ticks;
};

static std::string_view battery_state_string(SDL::PowerState state)
{
  switch (state) {
  case SDL::POWERSTATE_ERROR: return "ERROR";
  case SDL::POWERSTATE_UNKNOWN: return "UNKNOWN";
  case SDL::POWERSTATE_ON_BATTERY: return "ON_BATTERY";
  case SDL::POWERSTATE_NO_BATTERY: return "NO_BATTERY";
  case SDL::POWERSTATE_CHARGING: return "CHARGING";
  case SDL::POWERSTATE_CHARGED: return "CHARGED";
  default: break;
  }
  return "UNKNOWN";
}

struct Main : SDL::AppInterface
{
  static constexpr SDL::Point windowSz = {640, 480};

  SDL::Window window{
    SDL::CreateWindowAndRenderer("examples/input/gamepad-events",
                                 windowSz,
                                 0,
                                 nullptr)};
  SDL::RendererRef renderer{window.GetRenderer()};
  SDL::Color colors[64];
  std::list<EventMessage> messages;

  Main()
  {
    colors[0] = {255, 255, 255, 255};
    for (int i = 1; i < SDL::arraysize(colors); ++i) {
      colors[i].r = SDL::rand(255);
      colors[i].g = SDL::rand(255);
      colors[i].b = SDL::rand(255);
      colors[i].a = 255;
    }
    add_message(0, "Please plug in a gamepad.");
  }

  void add_message(unsigned jid, std::string_view fmt, auto&&... args)
  {
    EventMessage msg;
    msg.color = colors[static_cast<size_t>(jid) % SDL::arraysize(colors)];
    msg.start_ticks = SDL::GetTicks();
    msg.str = std::vformat(fmt, std::make_format_args(args...));
    messages.emplace_back(std::move(msg));
  }

  SDL::AppResult Event(const SDL::Event& ev) final
  {
    if (ev.type == SDL::EVENT_QUIT) return SDL::APP_SUCCESS;
    if (ev.type == SDL::EVENT_GAMEPAD_ADDED) {
      /* this event is sent for each hotplugged stick, but also each
       * already-connected gamepad during SDL_Init(). */
      auto which = ev.gdevice.which;
      SDL::Gamepad gamepad{which};
      if (!gamepad) {
        add_message(which,
                    "Gamepad {} added, but not opened: {}",
                    static_cast<unsigned int>(which),
                    SDL::GetError());
      } else {
        add_message(which, "Gamepad {} added", which);
        if (auto mapping = gamepad.GetMapping()) {
          add_message(which, "Gamepad {} mapping: {}", which, mapping);
        }
        gamepad.release(); // don't close it, we just want to know it's there.
      }
    } else if (ev.type == SDL::EVENT_GAMEPAD_REMOVED) {
      auto which = ev.gdevice.which;
      if (auto gamepad = SDL::GetGamepadFromID(which)) {
        gamepad.Close(); // the gamepad was unplugged.
      }
      add_message(which, "Gamepad {} removed", which);
    } else if (ev.type == SDL::EVENT_GAMEPAD_AXIS_MOTION) {
      /* these are spammy, only show every X milliseconds. */
      static Uint64 axis_motion_cooldown_time = 0;
      const Uint64 now = SDL::GetTicksMS();
      if (now >= axis_motion_cooldown_time) {
        auto which = ev.gaxis.which;
        axis_motion_cooldown_time = now + 100;
        add_message(which,
                    "Gamepad {} axis {} -> {}",
                    static_cast<unsigned int>(which),
                    ev.gaxis.axis,
                    ev.gaxis.value);
      }
    } else if (ev.type == SDL::EVENT_GAMEPAD_BUTTON_DOWN ||
               ev.type == SDL::EVENT_GAMEPAD_BUTTON_UP) {
      auto which = ev.gbutton.which;
      add_message(which,
                  "Gamepad {} button {} -> {}",
                  static_cast<unsigned int>(which),
                  SDL::GetGamepadStringForButton(
                    static_cast<SDL::GamepadButton>(ev.gbutton.button)),
                  ev.gbutton.down ? "PRESSED" : "RELEASED");
    } else if (ev.type == SDL::EVENT_JOYSTICK_BATTERY_UPDATED) {
      auto which = ev.jbattery.which;
      if (SDL::IsGamepad(which)) {
        /* this is only reported for joysticks, so make sure this joystick is
         * _actually_ a gamepad. */
        add_message(which,
                    "Gamepad {} battery -> {} - {}%",
                    static_cast<unsigned int>(which),
                    battery_state_string(ev.jbattery.state),
                    ev.jbattery.percent);
      }
    }

    return SDL::APP_CONTINUE;
  }

  SDL::AppResult Iterate() final
  {
    const auto now = SDL::GetTicks();
    const SDL::Nanoseconds msg_lifetime = SDL::Milliseconds(3500);

    renderer.SetDrawColor(SDL::Color{0, 0, 0, 255});
    renderer.RenderClear();

    float prev_y = 0.0f;
    std::vector<decltype(messages)::iterator> to_remove;
    for (auto it = messages.begin(); it != messages.end(); ++it) {
      const auto life_percent =
        ((now - it->start_ticks) * 256 / msg_lifetime) / 256.0f;
      if (life_percent >= 1.0f) { // msg is done.
        to_remove.emplace_back(it);
        continue;
      }
      SDL::FPoint p;
      p.x =
        (windowSz.x - (it->str.size() * SDL::DEBUG_TEXT_FONT_CHARACTER_SIZE)) /
        2.0f;
      p.y = windowSz.y * life_percent;
      if ((prev_y != 0.0f) &&
          ((prev_y - p.y) - SDL::DEBUG_TEXT_FONT_CHARACTER_SIZE < 2)) {
        it->start_ticks = now;
        break;
      }
      auto c = it->color;
      c.a = static_cast<Uint8>(c.a * (1.0f - (life_percent / 256.0f)));
      renderer.SetDrawColor(c);
      renderer.RenderDebugText(p, it->str);
      prev_y = p.y;
    }
    for (auto it : to_remove) messages.erase(it);

    renderer.Present();
    return SDL::APP_CONTINUE;
  }
};

SDL3PP_DEFINE_CLASS_CALLBACKS(Main,
                              SDL::INIT_VIDEO | SDL::INIT_GAMEPAD,
                              "Example Gamepad Events",
                              "1.0",
                              "com.example.input.gamepad-events")
