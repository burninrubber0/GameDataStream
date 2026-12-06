cmake_minimum_required(VERSION 3.23)
project(GameDataStream
	VERSION 2.0.0
	DESCRIPTION "A subclass of QDataStream intended to make handling video game assets easier."
	HOMEPAGE_URL https://github.com/burninrubber0/GameDataStream
	LANGUAGES CXX
)

find_package(Qt6 REQUIRED COMPONENTS Core)

option(GAMEDATASTREAM_BUILD_SHARED "Build GameDataStream as a shared library.")

if(GAMEDATASTREAM_BUILD_SHARED)
	add_library(GameDataStream SHARED)
else()
	add_library(GameDataStream STATIC)
endif()
add_library(GameDataStream::GameDataStream ALIAS GameDataStream)

target_sources(GameDataStream
	PRIVATE
		FILE_SET SOURCES
			BASE_DIRS
				src
			FILES
				src/gamedatastream.cpp
	PUBLIC
		FILE_SET HEADERS
			BASE_DIRS
				include
			FILES
				include/gamedatastream.h
)
target_compile_features(GameDataStream PUBLIC cxx_std_20)
target_link_libraries(GameDataStream PUBLIC Qt6::Core)
set_target_properties(GameDataStream PROPERTIES
	POSITION_INDEPENDENT_CODE ON
	WINDOWS_EXPORT_ALL_SYMBOLS ON
)

get_target_property(GAMEDATASTREAM_SOURCES GameDataStream SOURCE_SET)
get_target_property(GAMEDATASTREAM_HEADERS GameDataStream HEADER_SET)
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${GAMEDATASTREAM_SOURCES} ${GAMEDATASTREAM_HEADERS})
if(PROJECT_IS_TOP_LEVEL)
	set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT GameDataStream)
endif()
