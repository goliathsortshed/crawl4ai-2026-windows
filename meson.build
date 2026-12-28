project('crawl4ai_2026', 'c', version : '0.9.7', default_options : ['c_std=c11', 'warning_level=3'])

c = meson.get_compiler('c')
deps = [dependency('dl'), dependency('threads')]

executable('crawl4ai_2026', 'bin/main.c', 'src/playlist.c', 'src/events.c', 'src/options.c', dependencies : deps, install : true)
