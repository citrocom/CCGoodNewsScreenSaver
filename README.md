# CCGoodNewsScreenSaver

A Windows screen saver that shows **current good news** - solutions-oriented, positive stories from
hand-picked news sources, with headline, short teaser, source, date and a QR code that leads to the full
article.

![CCGoodNewsScreenSaver with buttons (interactive mode)](docs/screenshots/saver_sunrise_interactive.png)

*All screenshots show sample texts. In the screen saver, the news come from the feeds you selected.*

| | |
|---|---|
| ![Paper theme](docs/screenshots/saver_paper.png) | ![Night theme](docs/screenshots/saver_night.png) |
| *Theme "Paper (light)"* | *Theme "Night"* |

Settings on Windows 11 (the dialog follows the Windows display language):

![Settings dialog](docs/screenshots/settings.png)

## Features

- Current good news from curated RSS/Atom feeds - headline, teaser, source and date ("today", "yesterday", ...)
- **QR code** with the link to the article: scan it with your phone and read on
- **26 news sources in 10 languages, grouped by language** - switch a whole language or single sources on and off
- **Own feeds**: add any RSS or Atom feed (e.g. your local newspaper's good news or your company news on a
  network share)
- **Automatic health check** of every source: sources that do not work (any more) are skipped, see below
- **Interactive mode** (optional): the screen saver stays open when the mouse is moved - click a headline to open
  the article in your browser
- Filter: hide news containing certain words; hide news older than 1-60 days
- Color themes: Sunrise, Ocean, Forest, Lavender, Night, Paper (light) and Random
- Softly animated background, status bar with date and time (both optional)
- Font, text size and display time adjustable
- All monitors, primary monitor only or one specific monitor; optionally the same news on all monitors
- The news card moves a little from item to item (no burn-in)
- Works offline with the last downloaded news (cached for up to 7 days)
- Settings dialog **and** screen texts in 10 languages (see [Languages](#languages)) with tooltips for every setting
- Preview in the Windows screen saver settings, **Test** button in the settings dialog
- Per-monitor DPI aware, x64 and x86 builds

## Installation

1. Unpack the ZIP file.
2. Run `install.cmd` (it asks for administrator rights). It copies the matching `CCGoodNewsScreenSaver-x64.scr` or
   `CCGoodNewsScreenSaver-x86.scr` as `CCGoodNewsScreenSaver.scr` to `%SystemRoot%\System32` and opens the screen
   saver settings.
3. Select **CCGoodNewsScreenSaver** and click **Settings...**.

Alternatively: right-click `CCGoodNewsScreenSaver-x64.scr` (or `-x86.scr`) and choose **Install**.

The release files are signed (Markus Debus).

`uninstall.cmd` removes the screen saver, its settings and the news cache.

## Settings

| Setting | Description |
|---|---|
| Color theme | Sunrise, Ocean, Forest, Lavender, Night, Paper (light) or Random (default: a different theme at every start) |
| Font / Text size | Font of all texts and size of headline and teaser (1-10) |
| Display time | How long a news item is shown (6-60 s) |
| Show teaser / QR code / Animated background / Status bar | Switch the elements on or off |
| Monitors | All monitors, primary monitor only, or one specific monitor; optionally the same news on all monitors |
| Do not close when the mouse is moved | Interactive mode, see below |
| Language | Language of the settings and the screen texts - automatic (Windows display language) or chosen manually |
| News sources | Tree of all sources grouped by language: check a language to switch all its sources. Every source shows its status |
| All / None | Switch all sources on or off |
| Own feeds... | Editor for your own feeds, with import and export |
| Check now | Downloads all switched-on sources at once and shows whether they can be used |
| Update every | How often the sources are checked for new news (30 minutes to 12 hours) |
| Maximum age of news | Older news are hidden; a source without news in this period is skipped (1-60 days, default 7) |
| Use the online list of withdrawn feeds | See [Online notice list](#online-notice-list) |
| Filter | News whose headline or teaser contains one of these words or phrases are not shown |

**Defaults** resets everything except your own feeds and the language. **Test** starts the screen saver with the
current, not yet saved settings.

## Interactive mode

With **Do not close when the mouse is moved** switched on:

- Moving the mouse shows the cursor and the buttons **Previous**, **Open article**, **Next** and a close button
  (X). They disappear again after 4 seconds without movement; while they are visible, the current news item stays
  on screen.
- A click on the **headline**, the **QR code** or **Open article** closes the screen saver and opens the article in
  the default browser. Only `http://` and `https://` links are opened.
- The mouse wheel and the arrow keys (left/right) browse through the news, **Enter** opens the article.
- **Any other key** closes the screen saver as usual.

If "On resume, display logon screen" is set in the Windows screen saver settings, Windows locks the computer when
the screen saver closes - the browser then opens behind the logon screen.

## News sources

26 built-in sources in 10 languages (all can be switched on and off; by default the sources in the Windows display
language are on, English otherwise). Each one was checked for a working feed with current news when it was added;
the [health check](#health-check) takes care of sources that stop working later.

| Language | Source | Feed |
|---|---|---|
| German | Squirrel News (Deutsch) | https://squirrel-news.net/de/feed/ |
| German | Good News (goodnews.eu) | https://goodnews.eu/feed/ |
| German | Perspective Daily (public articles) | https://perspective-daily.de/article/feed/rss/public/ |
| German | RESET | https://reset.org/feed/ |
| English | Squirrel News (English) | https://squirrel-news.net/feed/ |
| English | Good News Network | https://www.goodnewsnetwork.org/feed/ |
| English | Positive News | https://www.positive.news/feed/ |
| English | Reasons to be Cheerful | https://reasonstobecheerful.world/feed/ |
| English | Good Good Good | https://www.goodgoodgood.co/articles/rss.xml |
| English | The Optimist Daily | https://www.optimistdaily.com/feed/ |
| English | Fix The News | https://fixthenews.com/feed |
| English | DailyGood | https://www.dailygood.org/feed |
| English | Sunny Skyz | https://www.sunnyskyz.com/rss_tebow.php |
| English | The Better India | https://thebetterindia.com/feed/ |
| English | Upworthy | https://www.upworthy.com/feeds/feed.rss |
| French | Positivr | https://positivr.fr/feed/ |
| French | Kaizen | https://www.kaizen-magazine.com/feed/ |
| Spanish | Cuéntame algo bueno | https://www.cuentamealgobueno.com/feed/ |
| Italian | Buone Notizie | https://www.buonenotizie.it/feed/ |
| Italian | Italia che Cambia | https://www.italiachecambia.org/feed/ |
| Portuguese | Só Notícia Boa | https://www.sonoticiaboa.com.br/feed/ |
| Dutch | Goed Nieuws | https://www.goednieuwssite.org/feed/ |
| Dutch | NU.nl Goed nieuws | https://www.nu.nl/rss/goed-nieuws |
| Polish | Dobre Wiadomości | https://dobrewiadomosci.net.pl/feed/ |
| Romanian | România Pozitivă | https://www.romaniapozitiva.ro/feed/ |
| Czech | Pozitivní zprávy | https://www.pozitivni-zpravy.cz/feed/ |

Suggestions for more sources (especially in languages with only one or two sources) are welcome - please open an
issue with the feed address.

CCGoodNewsScreenSaver is not affiliated with any of these publishers.

### Own feeds

Click **Own feeds...** in the settings. One feed per line:

```
Name | Address
Name | Address | Language
```

- The address must point to an RSS 2.0, RSS 1.0 (RDF) or Atom feed - `http://`, `https://`, a local file
  (`C:\News\feed.xml`) or a network share (`\\server\share\news.xml`).
- The language (two-letter code such as `de`, `en`, `fr`) decides in which group the feed appears; without a
  language it appears under "Other languages".
- Lines starting with `#` are comments. New feeds are switched on automatically.

Example:

```
Company news | \\fileserver\intranet\news.xml | de
My favorite blog | https://example.org/feed/ | en
```

### Health check

The availability of a feed can change at any time - a site is redesigned, a feed is moved or discontinued, a
domain expires. Every source is therefore checked at every download, and the result is shown in the settings:

| Status | Meaning | Used? |
|---|---|---|
| OK, n news | Works | yes |
| problem: ... (stored copy is used) | The last downloads failed; the last good copy is still shown | yes |
| unavailable for days | Fails for more than 7 days - the stored copy is too old | no |
| no news feed (any more) | The address delivers something else, e.g. an HTML page of a parked domain | no |
| no current news | The newest news item is older than the maximum age | no |
| no usable news | No news item with headline and web link | no |
| withdrawn | Switched off by the online notice list | no |

Further rules:

- A source that fails is retried with a growing pause (1x, 2x, 4x ... the update interval, at most once a day),
  so a broken server is not hammered.
- Feeds are downloaded with conditional requests (`If-None-Match` / `If-Modified-Since`): an unchanged feed costs
  almost no data.
- Downloads larger than 8 MB, items without a web link, links other than `http`/`https` and duplicate items are
  ignored; HTML in teasers is removed, typical boilerplate ("The post ... appeared first on ...") is cut off.
- If a feed is redirected to another site, the settings show it ("redirected to ...").

### Online notice list

If **Use the online list of withdrawn feeds** is on (default), the screen saver downloads the small text file
[`feeds/notices.txt`](feeds/notices.txt) from this repository at most once a day. A feed listed there is switched
off - for example if a publisher asks for its feed to be removed. The list can **only switch feeds off**; it never
adds addresses or content.

## News sources and rights

- Each installation downloads the feeds **directly from the publishers**; there is no server in between, and
  nothing is collected or forwarded.
- Only **headline, a short teaser and the link** of each item are shown - no images, no full texts. All rights to
  the news remain with the publishers.
- Showing the news on your own screen is private use. **Showing them on screens that other people can see (e.g.
  reception, waiting room, shop window) is a legal grey area** - please check this yourself before such a use, or
  ask the publisher.
- Publishers who do not want their feed to be offered: please open an issue - the feed is withdrawn via the online
  notice list at once and removed from the built-in list with the next release.

## Network and privacy

The screen saver connects only to

- the addresses of the switched-on feeds, at most once per update interval, and
- `raw.githubusercontent.com` for the online notice list, at most once a day (can be switched off).

It uses the proxy settings of Windows and identifies itself as
`Mozilla/5.0 (compatible; CCGoodNewsScreenSaver/<version>; +https://github.com/citrocom/CCGoodNewsScreenSaver)`.
The preview in the Windows screen saver settings never downloads anything.

## Languages

The settings dialog and the texts on the screen are available in English, German, French, Spanish, Italian,
Portuguese, Dutch, Polish, Romanian and Czech. By default the Windows display language is used (English if it is
not available); the language can also be chosen in the settings.

Translations live in `lang/<code>.txt` (`key=value`, UTF-8) and are embedded into the `.scr` as resources. To add a
language:

1. Copy `lang/en.txt` to `lang/<code>.txt` (two-letter ISO 639-1 code, e.g. `sv`) and translate the values.
   Keep placeholders such as `%d` and `%s` in the same order.
2. Add a line `LANG_<CODE> RCDATA "../lang/<code>.txt"` to `src/CCGoodNewsScreenSaver.rc`.
3. Run `python3 tools/check_lang.py` to check for missing keys and placeholders, then rebuild.

## Files

| What | Where |
|---|---|
| Settings | `HKEY_CURRENT_USER\Software\CITRO Computer\CCGoodNewsScreenSaver` (the **Test** button uses the subkey `Test`) |
| News cache and health records | `%LOCALAPPDATA%\CCGoodNewsScreenSaver\cache` |

## Command line

| Parameter | Meaning |
|---|---|
| `/s` | Run the screen saver |
| `/c` | Settings dialog (also without parameters) |
| `/p <hwnd>` | Preview in the given window |
| `/s /test` | Run with the "Test" settings of the settings dialog |
| `/s /offline` | Show only the cached news, download nothing |

## Building

- **Visual Studio / CMake:** `build.cmd` builds x64 and x86 and collects the release files in `dist\`.
- **MinGW-w64 on Linux:** `./build_mingw.sh` builds `bin/x64` and `bin/x86`.
- The feed module has a self test: `tests/test_feeds.cpp` (console program, also runs under Wine).
- `tests/feedcheck.cpp` checks a list of candidate feeds (`lang|name|url` per line) with the real feed code.
- `tools/make_icon.py` generates the icon, `tools/check_lang.py` checks the language files.

## License

CCGoodNewsScreenSaver is licensed under the GNU General Public License v3.0 or later, with an additional
attribution term according to section 7(b) - see [LICENSE](LICENSE) and [NOTICE](NOTICE).

QR codes are generated with the [QR Code generator library](https://www.nayuki.io/page/qr-code-generator-library)
by Project Nayuki (MIT license, `third_party/qrcodegen`).
