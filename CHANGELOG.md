# Changelog

## 1.3.0 - 2026-12-18

- "Good news" is now called **"positive news"** everywhere in the program (all 10 languages); the name of the
  screen saver stays CCGoodNewsScreenSaver. Settings: "Ratio of positive to general news"
- 37 technology portals in 10 languages (e.g. heise online, Golem.de, ComputerBase, Ars Technica, The Register,
  BleepingComputer, Le Monde Informatique, Xataka, Techzine, Security.NL, Root.cz) in the
  general news list, in a group of their own per language and switched off by default
- Feeds with blank lines before the XML declaration (e.g. some WordPress sites) are read correctly
- New option "Skip news without text" (on by default): news that are only a headline, with no or very little text
  (fewer than 40 letters/digits besides the headline), are not shown
- Sources that deliver headlines only were replaced: ORF.at -> DW Deutsch, RMF24 -> Polsat News,
  Spider's Web -> Chip.pl, Playtech.ro -> Gadget.ro; Sunny Skyz was removed

## 1.2.0 - 2026-12-18

- The monitor now goes into standby when the display timeout of the power plan expires: the screen saver
  swallowed the Windows request to switch the monitor off (SC_MONITORPOWER), so the monitor stayed on forever
- While the monitor is off, the screen saver pauses (no drawing) instead of rendering in the dark
- News archive: every news item of a source is kept (also after it left the feed) until it is older than the maximum
  age of news; at most 300 per source
- News are now drawn at random from all news of a type (good / general) instead of "newest first" per source; every
  item is shown once before the round starts over, the same source twice in a row is less likely, and an article
  that appears in two sources is shown once

## 1.1.0 - 2026-12-18

- General news in addition to good news: 37 built-in general news sources in all 10 languages (mostly public
  broadcasters and news agencies) in a separate list in the settings, grouped by language like the good news
- Adjustable mix of good and general news in steps of 5 % (default 75 % / 25 %; 100 % = good news only). Sources of
  a type that is not shown are not downloaded
- When both types are mixed, each item on the screen is marked "Good news" or "News"
- Own feeds for both lists: "Own feeds..." for good news and for general news; own feeds take part in the mix like
  the built-in sources of their list
- Word filter separately for good news and general news
- Settings of version 1.0 are kept; the general news sources in the display language are switched on once
- Feed dates with month names in other languages (e.g. Italian "dic", French "déc.") are understood
- Settings dialog: two source lists side by side, each with "All", "None", "Own feeds..." and a counter
- "Defaults" keeps your own feeds switched on

## 1.0.0 - 2026-12-17

First release.

- Current good news from RSS/Atom feeds: headline, teaser, source, date and a QR code with the link to the article
- 26 built-in news sources in 10 languages (German, English, French, Spanish, Italian, Portuguese, Dutch, Polish,
  Romanian, Czech), grouped by language; whole languages or single sources can be switched on and off
- Own feeds (http/https, local files, network shares) with import/export
- Automatic health check of every source: failing sources are retried with a growing pause and skipped when they
  are unavailable for days, deliver no feed (any more), have no current news or no usable items
- Optional online notice list to withdraw feeds (can only switch feeds off)
- "Check now" in the settings shows the status of every source
- Interactive mode: the screen saver stays open on mouse movement; click a headline (or the QR code or
  "Open article") to read the article in the browser; browse with buttons, mouse wheel or arrow keys
- Word filter and maximum age of news (default 7 days)
- Color themes Sunrise, Ocean, Forest, Lavender, Night, Paper (light) and Random (default); animated background and
  status bar
- Font, text size and display time adjustable
- All monitors, primary monitor or one specific monitor; optionally the same news on all monitors
- News cache for offline use, conditional downloads (ETag / Last-Modified)
- Settings and screen texts in 10 languages with tooltips: English, German, French, Spanish, Italian, Portuguese,
  Dutch, Polish, Romanian, Czech
- Preview mode, Test button, per-monitor DPI awareness, software rendering fallback
