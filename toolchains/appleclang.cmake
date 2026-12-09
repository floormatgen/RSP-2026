set(
  warning_flags
  "-Wall -Wextra -Wpedantic -Wconversion -Wold-style-cast -Wnon-virtual-dtor -Wcast-align -Wunused -Wformat=2 -Wshadow -Wimplicit-fallthrough"
)

if (RSP_SANITIZERS)
  set(sanitizer_flags "-fsanitize=address -fsanitize=pointer-compare -fsanitize=pointer-subtract -fsanitize=undefined")
else ()
  set(sanitizer_flags "")
endif ()

set(cxx_flags "${warning_flags} ${sanitizer_flags}")

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-g ${cxx_flags}")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO_INIT "-O3 -g ${cxx_flags}")
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-O3 ${cxx_flags}")
set(CMAKE_CXX_FLAGS_MINSIZEREL_INIT "-Os ${cxx_flags}")
