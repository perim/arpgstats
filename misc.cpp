#include "misc.h"

#include <algorithm>
#include <assert.h>
#include <limits>
#include <unordered_map>

damage_t to_damage_type(const std::string& str)
{
	if (str == "Physical") return damage_t::Physical;
	else if (str == "Fire") return damage_t::Fire;
	else if (str == "Cold") return damage_t::Cold;
	else if (str == "Lightning") return damage_t::Lightning;
	else if (str == "Poison") return damage_t::Poison;
	else { abort(); return damage_t::Poison; }
}

// Global tag registry, see misc.h.
static std::unordered_map<std::string, tag_t> tag_id;
static std::vector<std::string> tag_name = { "" }; // indexed by tag_t, 0 is reserved

static std::string_view trim(std::string_view s)
{
	const size_t b = s.find_first_not_of(" \t\r\n");
	if (b == std::string_view::npos) return "";
	const size_t e = s.find_last_not_of(" \t\r\n");
	return s.substr(b, e - b + 1);
}

tag_t find_tag(std::string_view in)
{
	const std::string_view s = trim(in);
	if (s.empty()) return 0;
	const auto found = tag_id.find(std::string(s));
	if (found != tag_id.end()) return found->second;
	return 0;
}

tag_t tag_from_string(std::string_view in)
{
	const std::string_view s = trim(in);
	if (s.empty()) return 0;
	std::string str(s);
	const auto found = tag_id.find(str);
	if (found != tag_id.end()) return found->second;
	assert(tag_name.size() <= std::numeric_limits<tag_t>::max());
	const tag_t id = (tag_t)tag_name.size();
	tag_name.push_back(str);
	tag_id.emplace(std::move(str), id);
	return id;
}

const std::string& tag_to_string(tag_t tag)
{
	if (tag >= tag_name.size()) return tag_name[0];
	return tag_name[tag]; // tag 0 is the reserved empty string
}

std::vector<tag_t> tags_from_string(std::string_view list, char delim)
{
	std::vector<tag_t> v;
	size_t start = 0;
	while (true)
	{
		const size_t end = list.find(delim, start);
		const std::string_view part = end == std::string_view::npos ? list.substr(start) : list.substr(start, end - start);
		const tag_t t = tag_from_string(part); // trims, and gives 0 for empty entries
		if (t != 0 && std::find(v.begin(), v.end(), t) == v.end()) v.push_back(t);
		if (end == std::string_view::npos) break;
		start = end + 1;
	}
	return v;
}

int get_tag_count()
{
	return (int)tag_name.size() - 1;
}

void clear_tags()
{
	tag_id.clear();
	tag_name.assign({ "" });
}
