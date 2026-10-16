# Setup

Run `git submodule update --init --recursive` to set up SDL3

Install Linux dependencies https://wiki.libsdl.org/SDL3/README-linux

Install emscripten if compiling to web https://emscripten.org/docs/getting_started/downloads.html

Python3 required if web target


## SDL extensions

```bash
git clone https://github.com/libsdl-org/SDL_xxxx.git vendored/SDL_xxxx
git submodule add https://github.com/libsdl-org/SDL_xxxx.git vendored/SDL_xxxx
```

0094FFFF