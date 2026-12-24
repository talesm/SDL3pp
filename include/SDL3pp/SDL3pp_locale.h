#ifndef SDL3PP_LOCALE_H_
#define SDL3PP_LOCALE_H_

#include <SDL3/SDL_locale.h>
#include "SDL3pp_stdinc.h"

namespace SDL {

/**
 * @defgroup CategoryLocale Locale Info
 *
 * SDL locale services.
 *
 * This provides a way to get a list of preferred locales (language plus
 * country) for the user. There is exactly one function: GetPreferredLocales(),
 * which handles all the heavy lifting, and offers documentation on all the
 * strange ways humans might have configured their language settings.
 *
 * @{
 */

/**
 * A struct to provide locale data.
 *
 * Locale data is split into a spoken language, like English, and an optional
 * country, like Canada.
 *
 * Language strings are ISO-639 language specifiers (such as "en" for English,
 * "de" for German, etc). Country strings are ISO-3166 country codes (such as
 * "US" for the United States, "CA" for Canada, etc). The country might be
 * nullptr if there's no specific guidance on them (so you might have `{ "en",
 * "US" }` for American English, but `{ "en", nullptr }` means "English
 * language, generically"). Language strings are never nullptr.
 *
 * Please note that not all of these strings are 2 characters; some are three or
 * more.
 *
 * @since This struct is available since SDL 3.2.0.
 *
 * @sa GetPreferredLocales
 */
using Locale = SDL_Locale;

/**
 * Report the user's preferred locale.
 *
 * This returns a nullptr-terminated array of pointers to locale information.
 * The returned list of locales are in the order of the user's preference. For
 * example, a German citizen that is fluent in US English and knows enough
 * Japanese to navigate around Tokyo might have a list like:
 *
 * ```cpp
 * {
 *     { "de", "DE" },
 *     { "en", "US" },
 *     { "jp", nullptr },
 *     nullptr
 * }
 * ```
 *
 * Someone from England might prefer British English (where "color" is spelled
 * "colour", etc), but will settle for anything like it:
 *
 * ```cpp
 * {
 *     { "en", "GB" },
 *     { "en", nullptr },
 *     nullptr
 * }
 * ```
 *
 * This function returns nullptr on error, including when the platform does not
 * supply this information at all.
 *
 * Note that this information is merely guidance; some platforms don't supply
 * it, some only supply a single language ever, some don't ever provide country
 * information, etc. Be prepared to receive surprising results and plan to have
 * fallbacks.
 *
 * This might be a "slow" call that has to query the operating system. It's best
 * to ask for this once and save the results. However, this list can change,
 * usually because the user has changed a system preference outside of your
 * program; SDL will send an EVENT_LOCALE_CHANGED event in this case, if
 * possible, and you can call this function again to get an updated copy of
 * preferred locales.
 *
 * @returns a nullptr terminated array of locale pointers on success.
 * @throws Error on failure.
 *
 * @threadsafety This function is not thread safe.
 *
 * @since This function is available since SDL 3.2.0.
 */
inline OwnArray<Locale*> GetPreferredLocales()
{
  int count = 0;
  auto data = SDL_GetPreferredLocales(&count);
  return OwnArray<Locale*>{CheckError(data), size_t(count)};
}

/// @}

} // namespace SDL

#endif /* SDL3PP_LOCALE_H_ */
