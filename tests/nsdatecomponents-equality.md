# NSDateComponents equality

Build nsdatecomponents-equality.m against Foundation (MRC) and run it under Darling. It checks isEqual: and hash: every component counts, an unset component differs from 0, calendars and time zones compare by value, and copies and archives equal their original. Expected values were observed on macOS 26.7.3.
