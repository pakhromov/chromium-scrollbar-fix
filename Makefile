CXX      ?= g++
CXXFLAGS ?= -O2

TARGET   := libscrollbar_fix.so
PACKAGES := hyprland lua libdrm
# Dependencies whose versions are part of Hyprland's plugin ABI hash.
ABI_DEPS := aquamarine hyprutils hyprgraphics hyprcursor hyprlang

.PHONY: all clean FORCE
.DELETE_ON_ERROR:

all: $(TARGET)

# Replace the library atomically so rebuilding cannot corrupt a loaded copy.
$(TARGET): main.cpp region.hpp version-compat.hpp
	$(CXX) -std=c++23 $(CXXFLAGS) -fPIC -shared -fno-gnu-unique -Wall -Wextra \
		-include ./version-compat.hpp $$(pkg-config --cflags $(PACKAGES)) \
		main.cpp -o $@.new $(LDFLAGS) $$(pkg-config --libs $(PACKAGES)) -ldl
	mv -f $@.new $@

# Match the dependency versions used by Hyprland's plugin ABI hash. Always
# regenerated, so the plugin is rebuilt after a Hyprland or library update.
version-compat.hpp: FORCE
	@set -e; { \
		echo '#pragma once'; \
		echo '#include <hyprland/src/version.h>'; \
		for package in $(ABI_DEPS); do \
			version=$$(pkg-config --modversion $$package); \
			macro=$$(echo $$package | tr a-z A-Z)_VERSION; \
			echo "#undef $$macro"; \
			echo "#define $$macro \"$$version\""; \
		done; \
	} > $@

clean:
	rm -f $(TARGET) $(TARGET).new version-compat.hpp
