# Localized strings from .loctable tables

Build BundleLocTable.m against Foundation/CoreFoundation and run under Darling. It creates a temporary bundle with `Localizable.loctable` (en and de tables, two plural entries) and an `Other` table present both as `en.lproj/Other.strings` and `Other.loctable`, then checks default-language, explicit-localization, missing-key, plural-entry (its format, and the text for 1 and 4), `.loctable`-over-`.strings` precedence (a QUIRK), missing-table and `NSBundle` lookups.

Without `.loctable` support every lookup returns its key; without the conversion of plural entries only the plural checks fail.
