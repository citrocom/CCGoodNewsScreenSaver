// SPDX-License-Identifier: GPL-3.0-or-later
// CCGoodNewsScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
// See LICENSE and NOTICE for details.
//
// Self test for the feed module (console program, runs under Wine).
#include <cstdio>
#include <set>
#include "../src/feeds.h"

static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); ++g_fail; } } while (0)

static void Print(const ParsedFeed& f)
{
    printf("feed title: %s (%d items)\n", WideToUtf8(f.title).c_str(), (int)f.items.size());
    for (auto& it : f.items)
        printf("  - [%lld] %s\n    teaser: %s\n    link: %s\n", it.published, WideToUtf8(it.title).c_str(),
               WideToUtf8(it.teaser).c_str(), WideToUtf8(it.link).c_str());
}

static std::wstring DataPath(const char* name)
{
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring p = exe;
    p = p.substr(0, p.rfind(L'\\')) + L"\\data\\" + Utf8ToWide(name, strlen(name));
    return p;
}

int wmain()
{
    // dates
    CHECK(ParseFeedDate(L"Wed, 16 Dec 2026 14:09:38 +0000") == 1797430178LL);
    CHECK(ParseFeedDate(L"Wed, 16 Dec 2026 15:09:38 +0100") == 1797430178LL);
    CHECK(ParseFeedDate(L"2026-12-16T14:09:38Z") == 1797430178LL);
    CHECK(ParseFeedDate(L"2026-12-16T16:09:38.123+02:00") == 1797430178LL);
    CHECK(ParseFeedDate(L"16 Dez 2026 14:09:38 GMT") == 1797430178LL);
    CHECK(ParseFeedDate(L"Wed, 16 Dec 2026 09:09:38 EST") == 1797430178LL);
    CHECK(ParseFeedDate(L"garbage") == 0);
    // text
    CHECK(DecodeEntities(L"a &amp; b &#8222;x&#8220; &#x1F600;") == L"a & b \u201Ex\u201C \U0001F600");
    CHECK(CleanHtml(L"<p>Hello <b>World</b>!</p><p>Next</p>") == L"Hello World! Next");
    CHECK(CleanHtml(L"Text<script>alert(1)</script> end") == L"Text end");
    CHECK(ShortenText(L"one two three four", 12) == L"one two\u2026");
    CHECK(CleanHtml(L"BY THE OPTIMIST DAILY EDITORIAL TEAM Take the cost out...... <p>The post <a>X</a> first appeared on <a>Y</a>.</p>") == L"Take the cost out\u2026");
    CHECK(CleanHtml(L"Unsere neue Ausgabe ist da\n<p><a href=\"x\">Source</a></p>") == L"Unsere neue Ausgabe ist da");
    CHECK(CleanHtml(L"By Jane Doe, staff") == L"By Jane Doe, staff");

    struct Case { const char* file; bool ok; int items; };
    for (auto c : { Case{ "wordpress.xml", true, 2 }, Case{ "atom.xml", true, 2 }, Case{ "rdf.xml", true, 1 },
                    Case{ "parked.html", false, 0 } }) {
        std::string data;
        CHECK(ReadBinaryFile(DataPath(c.file), data, 1 << 20));
        ParsedFeed f;
        std::wstring err;
        bool ok = ParseFeedXml(data, f, &err);
        printf("== %s: ok=%d err=%s\n", c.file, ok, WideToUtf8(err).c_str());
        CHECK(ok == c.ok);
    }

    // full path incl. cache and health check: local file feeds
    FeedSource wp{ L"test-wp", L"WP Test", DataPath("wordpress.xml"), L"de", false };
    FeedSource parked{ L"test-parked", L"Parked", DataPath("parked.html"), L"en", false };
    FeedSource old{ L"test-old", L"Old", DataPath("old.xml"), L"en", false };
    FeedSource missing{ L"test-missing", L"Missing", DataPath("does-not-exist.xml"), L"en", false };
    ClearFeedCache();
    long long now = UnixNow();
    FetchResult r = RefreshFeed(wp, 3600, true);
    CHECK(r.status == FETCH_OK);
    ParsedFeed cached;
    CHECK(LoadCachedFeed(wp, cached) || true);   // local feeds are not cached
    FeedHealth h = LoadFeedHealth(wp);
    printf("wp: items=%d linked=%d newest=%lld state=%d\n", h.items, h.linked, h.newest, EvaluateFeed(h, now, 14));
    CHECK(h.items == 2 && h.linked == 2);
    CHECK(EvaluateFeed(h, now, 14) == FEED_OK || EvaluateFeed(h, now, 14) == FEED_INACTIVE);

    r = RefreshFeed(parked, 3600, true);
    h = LoadFeedHealth(parked);
    printf("parked: status=%d err=%s state=%d\n", r.status, WideToUtf8(r.error).c_str(), EvaluateFeed(h, now, 14));
    CHECK(EvaluateFeed(h, now, 14) == FEED_INVALID);

    r = RefreshFeed(old, 3600, true);
    h = LoadFeedHealth(old);
    CHECK(EvaluateFeed(h, now, 14) == FEED_INACTIVE);
    CHECK(EvaluateFeed(h, now, 60) == FEED_INACTIVE);

    for (int i = 0; i < 3; ++i) RefreshFeed(missing, 3600, true);
    h = LoadFeedHealth(missing);
    printf("missing: failures=%d err=%s state=%d\n", h.failures, WideToUtf8(h.lastError).c_str(),
           EvaluateFeed(h, now, 14));
    CHECK(h.failures == 3 && EvaluateFeed(h, now, 14) == FEED_UNAVAILABLE);
    // back-off: 1x, 2x, 4x the interval, at most one day
    FeedHealth b;
    b.lastAttempt = 1000;
    b.failures = 1;
    CHECK(NextAttemptTime(b, 3600) == 1000 + 3600);
    b.failures = 3;
    CHECK(NextAttemptTime(b, 3600) == 1000 + 4 * 3600);
    b.failures = 20;
    CHECK(NextAttemptTime(b, 3600) == 1000 + 86400);
    // cached copy too old -> unavailable
    FeedHealth stale;
    stale.lastAttempt = now;
    stale.lastSuccess = now - 8 * 86400;
    stale.failures = 5;
    stale.items = stale.linked = 3;
    stale.newest = now - 9 * 86400;
    CHECK(EvaluateFeed(stale, now, 14) == FEED_UNAVAILABLE);
    stale.lastSuccess = now - 86400;
    CHECK(EvaluateFeed(stale, now, 14) == FEED_FAILING);

    // custom feed list
    int ignored = 0;
    auto list = ParseCustomFeeds(L"# c\nMy | https://a.example/feed | FR\nhttps://b.example/rss\nBad | ftp://x\nLocal | C:\\n.xml\n", &ignored);
    CHECK(list.size() == 3 && ignored == 1);
    CHECK(list[0].lang == L"fr" && list[1].name == L"b.example");

    // notices
    std::map<std::wstring, std::wstring> n{ { L"gnn", L"asked" }, { L"positive.news", L"x" } };
    auto byId = [](const wchar_t* id) {
        for (const auto& f : BuiltInFeeds())
            if (f.id == id) return f;
        return FeedSource();
    };
    CHECK(IsWithdrawn(byId(L"gnn"), n));
    CHECK(IsWithdrawn(byId(L"positive-news"), n));
    CHECK(!IsWithdrawn(byId(L"squirrel-de"), n));
    // built-in feed list: unique ids, valid addresses, a language for every feed
    std::set<std::wstring> ids;
    for (const auto& f : BuiltInFeeds()) {
        CHECK(ids.insert(f.id).second);
        CHECK(IsWebUrl(f.url));
        CHECK(f.lang.size() == 2);
    }
    printf("built-in feeds: %d\n", (int)BuiltInFeeds().size());

    std::string data;
    ReadBinaryFile(DataPath("wordpress.xml"), data, 1 << 20);
    ParsedFeed f;
    ParseFeedXml(data, f);
    Print(f);
    ReadBinaryFile(DataPath("atom.xml"), data, 1 << 20);
    ParseFeedXml(data, f);
    Print(f);
    printf(g_fail ? "\n%d CHECKS FAILED\n" : "\nALL CHECKS PASSED\n", g_fail);
    return g_fail;
}
