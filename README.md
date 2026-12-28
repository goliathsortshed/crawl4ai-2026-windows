<p align="center"><img src="screenshots/logo.png" alt="Crawl4AI 2026 logo" width="96"></p>
<h1 align="center">Crawl4AI 2026</h1>
<p align="center">Open source crawler that turns web pages into clean Markdown and typed JSON for RAG pipelines and AI agents, with a CLI, a Python API and a Docker server</p>
<p align="center"><b>Crawl4AI 2026 0.9.7 — free download for Windows 10/11 (full version, offline installer, x64) · Updated December 2026</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-GPL--3.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-0.9.7-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_crawl4ai-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Crawl4AI is an open source web crawler built for one job: taking pages apart and handing them to a language model in a shape it can read. The output is Markdown with headings, tables and code intact, plus a filtered version that drops menus, footers and other boilerplate, or structured JSON pulled out with a CSS schema or an LLM. The project is Apache-2.0, lives in unclecode/crawl4ai, and on 28 December 2026 the repository showed 89,525 stars, 9,425 forks, a last push on 25 December and a current release of v0.9.7 published on 24 December 2026.

The install is pip. pip install -U crawl4ai, then crawl4ai-setup installs the Playwright Chromium build and crawl4ai-doctor checks that everything resolved. Python 3.10 or newer is required. On Windows 10 and 11 x64 this is a normal Python package: it runs in a PowerShell window, needs no WSL and no Docker unless you want the server. For the server route there is a Docker image, unclecode/crawl4ai:latest, that listens on port 11235 and serves /md, /html, /crawl, /crawl/stream, /screenshot, /pdf and /execute_js behind a token you generate yourself.

The core object is AsyncWebCrawler. One call to arun returns the raw HTML, the cleaned Markdown, links, images, media, metadata and the status of every step, so a scraper can branch on what actually happened instead of parsing error strings. For batches there is arun_many with a memory adaptive dispatcher: the screenshots below show its performance monitor, where every task id has a URL, a status, current and peak memory, and a duration, and the summary row reports active tasks and totals. It is a small thing, but it is the part people miss when a 500 page crawl dies at page 300.

Beyond single pages, Crawl4AI does deep crawls breadth first, depth first or best first, with a resume state so an interrupted run can pick up where it stopped. AdaptiveCrawler is the more interesting mode: you give it a query and it keeps crawling until it judges it has seen enough to answer, instead of a fixed page count. AsyncUrlSeeder finds candidates from sitemaps and Common Crawl, DomainMapper maps where things sit on a site, and prefetch mode skips rendering for URLs it can already classify, which the project says is five to ten times faster on link discovery.

Browser control is where the red team crowd gets value out of it. There are persistent browser profiles with saved logins and cookies, remote browsers over CDP, named sessions that survive across steps, authenticated proxies with rotation, enable_stealth plus an undetected browser adapter, and a choice of Chromium, Firefox or WebKit. Hooks let you run code at each stage of a crawl, caching skips pages you already visited, and the CLI wraps the common cases: crwl <url> -o markdown for a single page, crwl <url> --deep-crawl bfs --max-pages 10 for a small site, and crwl <url> -q "question" to ask an LLM about the page.

The two screenshots here come from the project repository. The performance monitor is the dispatcher UI shipped with the Docker server. The other frame is an example from the docs showing a Python call to the Crawl4AI API endpoint with a single URL, screenshot enabled, and the keys of the first result printed.

## Screenshots

![Crawl4AI dispatcher performance monitor listing crawl tasks with URL, status, current and peak memory and duration above a summary row](screenshots/crawl4ai-2026-1.jpg)

![Crawl4AI example showing a Python requests call to the crawl API with a single URL, screenshot enabled and the keys of the first result printed](screenshots/crawl4ai-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_crawl4ai-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features


- **Markdown an LLM can read:** Headings, lists, tables and code blocks come out in order, with page links turned into a numbered reference list. Fit Markdown strips the parts a model does not need: PruningContentFilterLXML drops boilerplate, BM25ContentFilter keeps what matches a query, and LLMContentFilter does the same job with a model when accuracy matters more than speed.
- **Structured extraction without a model:** JsonCssExtractionStrategy, JsonXPathExtractionStrategy and RegexExtractionStrategy pull typed fields from a schema. generate_schema writes a reusable schema from a description so you do not hand write selectors the first time. For long pages there are topic, regex and sentence chunkers, plus CosineStrategy to rank chunks against a query.
- **LLM extraction into a schema:** LLMExtractionStrategy takes a Pydantic model or a JSON schema and any provider supported by the bundled litellm fork. The output is validated JSON rather than a paragraph of prose, which is the difference between a usable dataset and another regex apology.
- **Browser control for hard sites:** Persistent profiles carry logins and cookies between runs, sessions keep state across a multi-step crawl, and remote browsers connect over the Chrome DevTools Protocol so you can drive a Chrome you already have open. Proxies accept authentication and rotate. enable_stealth plus the undetected browser adapter cover the anti-bot middle ground, and headers, user agents, viewports and user scripts are all configurable.
- **Deep and adaptive crawling:** Deep crawl runs BFS, DFS or best-first with max depth and max pages limits, filters and a resume_state file so a crash costs you a page instead of a night. AdaptiveCrawler instead crawls until it can answer a given query, which is usually cheaper than crawling a site to a fixed depth and throwing most of it away.
- **URL discovery:** AsyncUrlSeeder pulls candidates from sitemaps and Common Crawl, DomainMapper builds a map of a site's sections, and prefetch=True classifies URLs before rendering them, which the project measures at five to ten times faster than the naive path.
- **Batches with a memory adaptive dispatcher:** arun_many runs many URLs at once and throttles when memory pressure rises instead of letting the box thrash. The dispatcher's performance monitor, shown in the screenshot, lists each task with its status, peak memory and duration, and summarises cumulative memory usage.
- **Screenshots, PDFs and raw media:** Any page can be returned as a screenshot or a PDF. Links, images, audio, video, srcset entries, iframes and metadata are collected separately, and raw: or file:// inputs let you feed it HTML you already have.
- **Hooks and caching:** Hooks fire at defined points in a crawl, so a project can log, rewrite or abort. Caching skips pages already fetched, which matters when you rerun a pipeline on a schedule.
- **Docker server and CLI:** The image ships a REST API with token auth, a monitoring dashboard, a playground and an MCP endpoint that Claude Code or another agent can connect to. Locally the crwl command covers single pages, deep crawls and question answering without writing Python.
- **A hosted option for people who ask for one:** Crawl4AI Cloud is the vendor's paid API with a free tier of 1,000 credits a month, billed per call, and it adds web search, SERP and answer endpoints the library does not have. Nothing in the self-hosted package requires it: the repo is the full Apache-2.0 crawler, and pip plus Playwright is the whole install.

## What's new in 0.9.7

- **Markdown an LLM can read**
- **Structured extraction without a model**
- **LLM extraction into a schema**
- **Browser control for hard sites**

## How to install

1. Install Python 3.10 or 3.12, create a virtual environment, then run pip install -U crawl4ai. On Windows use a normal PowerShell window; no WSL is needed for the library.
2. Run crawl4ai-setup once to install the Playwright Chromium build. If it fails behind a proxy, run python -m playwright install --with-deps chromium by hand, then run crawl4ai-doctor to confirm the install is healthy.
3. Crawl one page from Python: import asyncio, from crawl4ai import AsyncWebCrawler, then open the crawler in an async context and call arun on a URL. result.markdown holds the cleaned page, result.links and result.media the side data.
4. From the command line, crwl https://example.com -o markdown writes the Markdown to stdout, and crwl <url> --deep-crawl bfs --max-pages 10 walks a small site breadth first.
5. Add structure. For repeatable fields write a CSS or XPath schema, or describe the output once and let generate_schema build it. For messy pages pass a Pydantic model to LLMExtractionStrategy and set your provider with crwl config.
6. For batches use arun_many with a dispatcher. Watch the performance monitor if you run the Docker server, and set a cache directory so reruns skip pages you already have.
7. For a long crawl give deep crawl a resume_state path. If the run dies, start it again with the same path and it continues from the saved frontier.
8. For multi-step flows that need a login, create a persistent browser profile or a named session, authenticate once, and reuse the profile name in later runs. Proxies with rotation go in the same browser config.
9. To expose it on a network, set CRAWL4AI_API_TOKEN and run the Docker image on port 11235. The dashboard is at /dashboard, the playground at /playground, and the endpoints accept a bearer token.
10. To update, repeat pip install -U crawl4ai and crawl4ai-setup, or pull the newer Docker tag. Result formats and strategy signatures change between minor versions, so read the changelog before upgrading a production pipeline.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit. macOS and Linux are supported the same way through Python. The Docker server image is published for AMD64 and ARM64 | Windows 11 x64 with PowerShell 7 |
| Python | Python 3.10 or newer. The package metadata pins requires-python >= 3.10 | Python 3.12 in a virtual environment |
| Install | pip install -U crawl4ai, then crawl4ai-setup to install the Playwright Chromium build and crawl4ai-doctor to verify | A dedicated venv per project so Playwright versions do not collide with other tools |
| Browsers | Playwright drives Chromium, Firefox or WebKit. crawl4ai-setup installs Chromium, the others come from python -m playwright install | Chromium only, which is what the setup script pulls |
| Memory (RAM) | A single page crawl sits around 100 MB of browser memory; the dispatcher in the screenshot reports roughly 23 MB per completed task and 2.3 GB cumulative in its summary row | 4 GB free for batches of 50 or more URLs, 8 GB for a Docker server with pre-warmed pages |
| Disk Space | Playwright's Chromium plus the Python dependencies take a little over 1 GB | An SSD with 3 GB free, more if you keep a cache directory |
| LLM access | Only needed for LLMExtractionStrategy, LLMContentFilter and crwl -q. CSS, XPath and regex extraction run with no model at all | Any OpenAI compatible endpoint, local or hosted, configured once with crwl config |
| Network | Internet access for the pages you crawl. The Docker server needs a CRAWL4AI_API_TOKEN set before it will answer from outside its container | A proxy pool if you crawl high volume, since the project ships proxy rotation with authentication |

## Compatibility

- Windows 10 and Windows 11 x64 through plain Python and Playwright; no WSL required for the library
- Python 3.10 and newer; package metadata declares requires-python >= 3.10
- Browsers: Chromium installed by crawl4ai-setup, plus Firefox and WebKit through Playwright, and any Chrome reachable over CDP
- Docker server images for AMD64 and ARM64, or run it in Docker Desktop or WSL2 on Windows
- Extraction strategies: CSS, XPath, regex, cosine similarity and LLM extraction through the bundled litellm fork
- LLM providers: anything litellm can reach, local or hosted, or none at all for CSS and regex extraction
- MCP endpoint on the self-hosted server for Claude Code, Codex, Cursor and OpenCode
- Hosted alternative: Crawl4AI Cloud with /scrape, /extract, /search, /serp and /answer, free tier of 1,000 credits a month
- Output formats: Markdown, fit Markdown, raw HTML, JSON, screenshots and PDFs

## FAQ

<details>
<summary>Is Crawl4AI free?</summary>

The crawler in the repository is Apache-2.0 and costs nothing. The vendor also runs Crawl4AI Cloud, a hosted API with a free tier of 1,000 credits a month and paid plans, which adds search, SERP and answer endpoints and runs the browsers for you. You do not need the cloud to use the library, and nothing in the package phones home to it.

</details>

<details>
<summary>Do I need an LLM key to use it?</summary>

No. Markdown generation, CSS and XPath extraction, regex extraction, chunking, deep crawl and the Docker API all work without any model. A key is only used for LLMExtractionStrategy, LLMContentFilter and crwl -q, which are optional extras.

</details>

<details>
<summary>Does it work on Windows without Docker?</summary>

Yes. It is a Python package with Playwright as its browser driver, and both install and run on Windows 10 and 11 x64. Docker is only needed if you want the HTTP server with its dashboard and playground. If Docker Desktop is what you have, the AMD64 image runs there or in WSL2.

</details>

<details>
<summary>Why does Playwright's Chromium need a separate setup step?</summary>

pip installs the Python binding, not the browser binary. crawl4ai-setup downloads and patches the browser build that the package expects. Skipping it is the most common cause of a crawl that fails on the first page with a browser launch error, which is also what crawl4ai-doctor is there to diagnose.

</details>

<details>
<summary>What is the difference between deep crawl and adaptive crawl?</summary>

Deep crawl is a graph walk: pick BFS, DFS or best-first, set max depth and max pages, and it visits that many pages, with filters to steer it. AdaptiveCrawler is goal driven: you pass a query and it stops when it decides it has collected enough to answer, so the page count varies per site.

</details>

<details>
<summary>How does it deal with bot detection?</summary>

It has enable_stealth and an undetected browser adapter, persistent profiles with real logins, proxy rotation, custom headers and user agents, and remote CDP connections. That covers most mid-tier detection. For anything past that the honest answer is that you are in an arms race and no tool wins it for good.

</details>

<details>
<summary>Can I feed the output straight into a vector store?</summary>

That is the intended path. result.markdown or the fit Markdown goes to your chunker and embedding step, result.links and result.media go wherever you track sources, and for long pages the built-in topic, regex and sentence chunkers save writing your own splitter.

</details>

<details>
<summary>Does it handle pages that load content with JavaScript?</summary>

Yes. Crawling runs in a real browser, and you can wait for a selector, execute JavaScript, or scan the full page to trigger infinite scroll and lazy images. Screenshots and PDFs also come from the rendered page, not the raw HTML.

</details>

<details>
<summary>Is the version number in the screenshots out of date?</summary>

The screenshots are frames from the project's own documentation and Docker server assets, recorded against an earlier build. The layout described here is the one shipped in v0.9.7: the dispatcher monitor with its task table, and the API example with a single URL and screenshot enabled.

</details>

<details>
<summary>Where can I download Crawl4AI 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the Crawl4AI 2026 0.9.7 offline installer guide for Windows 10/11 (x64) with system requirements, screenshots and FAQ. Keywords: crawl4ai 2026 free download, crawl4ai 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_crawl4ai-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>


*Search tags: crawl4ai 2026 · crawl4ai 2026 free download · crawl4ai 2026 full version · crawl4ai 2026 offline installer · crawl4ai 2026 windows 11 · crawl4ai 2026 windows 10 · crawl4ai 2026 setup · crawl4ai 2026 x64*

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the GPL-3.0 License. Copyright (c) 2026 Dmitri Sokolov.
