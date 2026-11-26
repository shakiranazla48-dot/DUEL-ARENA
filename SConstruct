

#!/usr/bin/env python

env = SConscript(
    "godot-cpp/SConstruct",
    {"api_version": "4.7"}
)

env.Append(CPPPATH=["src"])

sources = Glob("src/*.cpp")

library = env.SharedLibrary(
    "project/bin/duel_arena",
    source=sources
)

Default(library)
