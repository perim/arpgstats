CMAKE_MINIMUM_REQUIRED(VERSION 3.22)
PROJECT(arpgstats VERSION 0.1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# libdicey: by default the vendored copy in external/libdicey. If ARPGSTATS_DICEY_PATH is
# set, it should point to a prebuilt libdicey library file (eg the user's own copy) and
# that gets linked instead. Note that the arpgstats headers include the vendored libdicey
# headers, so the external library must be built from an ABI compatible version.
if(ARPGSTATS_DICEY_PATH)
	CMAKE_PATH(ABSOLUTE_PATH ARPGSTATS_DICEY_PATH OUTPUT_VARIABLE ARPGSTATS_DICEY_PATH)
	if(NOT EXISTS "${ARPGSTATS_DICEY_PATH}")
		message(FATAL_ERROR "ARPGSTATS_DICEY_PATH does not point to an existing library: ${ARPGSTATS_DICEY_PATH}")
	endif()
	GET_FILENAME_COMPONENT(ARPGSTATS_DICEY_EXT "${ARPGSTATS_DICEY_PATH}" EXT)
	if(ARPGSTATS_DICEY_EXT STREQUAL ".so" OR ARPGSTATS_DICEY_EXT STREQUAL ".dylib" OR ARPGSTATS_DICEY_EXT STREQUAL ".dll")
		ADD_LIBRARY(arpgstats_dicey SHARED IMPORTED)
	else()
		ADD_LIBRARY(arpgstats_dicey STATIC IMPORTED)
	endif()
	SET_TARGET_PROPERTIES(arpgstats_dicey PROPERTIES IMPORTED_LOCATION "${ARPGSTATS_DICEY_PATH}")
	message(STATUS "arpgstats: linking against external libdicey ${ARPGSTATS_DICEY_PATH}")
else()
	ADD_SUBDIRECTORY(external/libdicey ${CMAKE_BINARY_DIR}/libdicey)
	ADD_LIBRARY(arpgstats_dicey ALIAS dicey)
endif()

# The arpgstats library. Other projects can add_subdirectory() us and link arpgstats, or
# `cmake --install` us when built standalone and link the installed library.
ADD_LIBRARY(arpgstats STATIC
	arpgstats.h
	base.h
	csv.h
	creature.cpp
	creature.h
	item.cpp
	item.h
	misc.cpp
	misc.h
	mods.cpp
	mods.h
	util.h
)
TARGET_INCLUDE_DIRECTORIES(arpgstats PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
TARGET_LINK_LIBRARIES(arpgstats PUBLIC arpgstats_dicey)

# Everything below only applies when arpgstats is the top level project, not a subdirectory
# of another project (eg the game building it via add_subdirectory).
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
	# Install the library, the headers (keeping the relative layout the quoted includes
	# rely on, so `#include <arpgstats/creature.h>` works) and the data files.
	install(TARGETS arpgstats ARCHIVE DESTINATION lib)
	install(FILES arpgstats.h base.h csv.h creature.h item.h misc.h mods.h util.h DESTINATION include/arpgstats)
	install(FILES external/csv.hpp DESTINATION include/arpgstats/external)
	install(FILES external/libdicey/dice.h external/libdicey/dmath.h external/libdicey/perten.h DESTINATION include/arpgstats/external/libdicey)
	install(DIRECTORY data/ DESTINATION share/arpgstats/data)

	# Copy the test data into the build directory. This is a build rule with the data files as
	# dependencies, so the copy stays up to date when they change (no reconfigure needed).
	FILE(GLOB_RECURSE ARPGSTATS_DATA_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/data/*")
	ADD_CUSTOM_COMMAND(
		OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/data.stamp
		 COMMAND ${CMAKE_COMMAND} -E rm -rf ${CMAKE_CURRENT_BINARY_DIR}/data
		 COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/data ${CMAKE_CURRENT_BINARY_DIR}/data
		 COMMAND ${CMAKE_COMMAND} -E touch ${CMAKE_CURRENT_BINARY_DIR}/data.stamp
		 DEPENDS ${ARPGSTATS_DATA_FILES}
		 COMMENT "Copying test data")
	ADD_CUSTOM_TARGET(data_copy ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/data.stamp)

	enable_testing()
	set(CMAKE_CTEST_ARGUMENTS "--output-on-failure")

	ADD_EXECUTABLE(stats_test tests/stats_test.cpp)
	TARGET_LINK_LIBRARIES(stats_test arpgstats)
	ADD_TEST(NAME stats_test COMMAND stats_test)

	ADD_EXECUTABLE(perf_stats tests/perf_stats.cpp)
	TARGET_LINK_LIBRARIES(perf_stats arpgstats)
	ADD_TEST(NAME perf_stats COMMAND perf_stats)

	ADD_EXECUTABLE(mods_test tests/mods_test.cpp)
	TARGET_LINK_LIBRARIES(mods_test arpgstats)
	ADD_DEPENDENCIES(mods_test data_copy)
	ADD_TEST(NAME mods_test COMMAND mods_test)

	ADD_EXECUTABLE(item_test tests/item_test.cpp)
	TARGET_LINK_LIBRARIES(item_test arpgstats)
	ADD_DEPENDENCIES(item_test data_copy)
	ADD_TEST(NAME item_test COMMAND item_test)

	ADD_EXECUTABLE(creature_test tests/creature_test.cpp)
	TARGET_LINK_LIBRARIES(creature_test arpgstats)
	ADD_DEPENDENCIES(creature_test data_copy)
	ADD_TEST(NAME creature_test COMMAND creature_test)

	ADD_EXECUTABLE(csv_test tests/csv_test.cpp)
	TARGET_LINK_LIBRARIES(csv_test arpgstats)
	ADD_TEST(NAME csv_test COMMAND csv_test)

	ADD_EXECUTABLE(misc_test tests/misc_test.cpp)
	TARGET_LINK_LIBRARIES(misc_test arpgstats)
	ADD_TEST(NAME misc_test COMMAND misc_test)
endif()
