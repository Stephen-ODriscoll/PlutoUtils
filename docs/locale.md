# Pluto Utils
[Back to README](../README.md#documentation)

## locale.hpp

### PLUTO_LOCALE_NO_STATIC
Define this macro as 1 to create a new **std::locale** for each call. Otherwise, a local static instance will be used. Defaults to 0.

### PLUTO_LOCALE_DEFAULT_LOCALE
Define this macro to be a locale name. Sets the default locale. Defaults to **"en_US.UTF-8"**.

### c_locale()
Returns a reference to a local static **std::locale** for the C locale. Define [PLUTO_LOCALE_NO_STATIC](#PLUTO_LOCALE_NO_STATIC) as 1 to avoid using local statics.

### system_locale()
Returns a reference to a local static **std::locale** for the system locale. Define [PLUTO_LOCALE_NO_STATIC](#PLUTO_LOCALE_NO_STATIC) as 1 to avoid using local statics.

### default_locale()
Returns a reference to a local static **std::locale** for the default locale. See [PLUTO_LOCALE_DEFAULT_LOCALE](#PLUTO_LOCALE_DEFAULT_LOCALE). Define [PLUTO_LOCALE_NO_STATIC](#PLUTO_LOCALE_NO_STATIC) as 1 to avoid using local statics.

### use_facet()
Requires a template argument for the elements. Takes a **std::locale**. Returns a reference to its **std::ctype** facet using **std::use_facet()**.
