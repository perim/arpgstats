#include "misc.h"

#include <assert.h>

// The tag registry assigns ids in first-seen order and never renumbers.
void test_tag_registry()
{
	clear_tags();
	assert(get_tag_count() == 0);
	assert(tag_from_string("") == 0);
	assert(tag_from_string("   ") == 0);
	assert(find_tag("") == 0);
	assert(find_tag("   ") == 0);
	assert(find_tag("Brimstone") == 0);
	assert(get_tag_count() == 0); // empty strings and find_tag never register

	const tag_t a = tag_from_string("Brimstone");
	const tag_t b = tag_from_string("Venomous");
	assert(a == 1 && b == 2); // first-seen order
	assert(tag_from_string("Brimstone") == a); // stable
	assert(tag_from_string("  Brimstone ") == a); // trimmed
	assert(find_tag("Brimstone") == a);
	assert(find_tag("  Brimstone ") == a);
	assert(find_tag("NonExistent") == 0);
	assert(tag_to_string(a) == "Brimstone");
	assert(tag_to_string(0) == "");
	assert(tag_to_string(9999) == ""); // out of bounds returns empty string
	assert(get_tag_count() == 2);

	// clear_tags resets the registry
	clear_tags();
	assert(get_tag_count() == 0);
	assert(find_tag("Brimstone") == 0);
	assert(tag_to_string(0) == "");
	const tag_t fresh = tag_from_string("Brimstone");
	assert(fresh == 1);
	assert(tag_from_string("Venomous") == 2);
}

// Delimited lists are trimmed, empty entries are skipped and duplicates removed.
void test_tags_from_string()
{
	const std::vector<tag_t> v = tags_from_string("Lycan, Loki ,");
	assert(v.size() == 2);
	assert(v.at(0) == tag_from_string("Lycan"));
	assert(v.at(1) == tag_from_string("Loki"));
	assert(tags_from_string("").empty());
	assert(tags_from_string("  ").empty());

	const std::vector<tag_t> dup = tags_from_string("Loki, Loki ,Lycan");
	assert(dup.size() == 2);
	assert(dup.at(0) == tag_from_string("Loki"));
	assert(dup.at(1) == tag_from_string("Lycan"));
}

int main()
{
	test_tag_registry();
	test_tags_from_string();
	return 0;
}
