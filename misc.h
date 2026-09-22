#pragma once

#include "base.h"

#include <string>
#include <string_view>
#include <vector>

enum class damage_t
{
	Physical,
	Fire,
	Cold,
	Lightning,
	Poison,
};

damage_t to_damage_type(const std::string& str);

/// Tags are global identifiers shared by creatures, items, mods and levels. Any tag
/// string found in the CSV data is registered on first encounter, in load order, so
/// tag_t values are deterministic for a given load sequence (like creature and mod
/// type indices). tag_t 0 means "no tag" and is reserved. The registry is process
/// global and accumulative: reloading data never renumbers existing tags.

/// Convert a tag string to a tag_t, registering a new tag if it is not already seen.
/// Empty (or whitespace only) strings return 0.
tag_t tag_from_string(std::string_view str);

/// Look up a tag_t by string without registering it if not found.
/// Empty (or whitespace only) strings, or unregistered tags, return 0.
tag_t find_tag(std::string_view str);

/// Convert a tag_t back to its string. tag_t 0 gives the empty string.
const std::string& tag_to_string(tag_t tag);

/// Parse a delimited tag list, eg "Brimstone, Venomous". New tags are registered,
/// whitespace is trimmed, empty entries are skipped and duplicates removed.
std::vector<tag_t> tags_from_string(std::string_view list, char delim = ',');

/// The number of tags registered so far.
int get_tag_count();

/// Clear all registered tags. Primarily for testing and data reloading.
void clear_tags();
