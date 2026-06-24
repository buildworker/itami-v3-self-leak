# what happened
- source code got leaked on hvh.net by the loader developer (for whatever reason) so i'm self leaking - maybe its going to be useful to somebody

# about the project
- minimalistic cs2 external that aims to use as little external dependencies? libraries? whatever. as possible - such as imgui or whatever
- the rendering and menu frameworks are built on a custom framework using directX 11 and a wrapper called [daisy](https://github.com/43ongah9aihtdgoihdsgh32089oeh/daisy-dx11)
- uses a IOTCL driver with blocks of batch reads scattered around the entire project (to minimize RPMs)
- very little pc resource usage #flex

# before you think you got yourself a free external that works perfectly
- look into downloads.cpp and you'll see code that downloads map files (to process parsing), the parser does automatically dump .map files but ONLY if you have .vphys files of the maps. so theres that
- without DXSDK i think the fonts are broken? idk, people who have only touched chatgpt inside their IDEs cannot manage to compile a simple cheat from what i've seen
- update the offsets in offsets.h and if there's a major update open schemasystem.dll in IDA and get to work (its easy i promise)

# things worth seeing / pasting
- probably the triggerbot (has seed!!!) / autowall those are pretty nice
- structs / math are nice too
- tls stub shit / optimizations if u dont want esp lags
- fullscreen overlay commented out in window_handler.cpp
- mouse accumulator
- console hijack? (PoC)
- game sdk (debatable)

# how to build
- download microsoft directX sdk (https://www.microsoft.com/en-us/download/details.aspx?id=6812)
- **MAKE SURE TO SET THE DXSDK DIRECTORY TO YOURS IN PROJECT SETTINGS**
- set build config to developer-optimize
- ctrl+b
- enjoy wow

# additional information for GEEKS
- schema dumper is PASTED (lol)
- vpk decompilation is pasted? from S2V
- i admit to personal AI usage for some minor things :)

# credits
- me 
- @43ongah9aihtdgoihdsgh32089oeh (taught me a lot of things and wrote very good code unlike me)

have fun!
