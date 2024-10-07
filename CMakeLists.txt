cmake_minimum_required(VERSION 3.22)
project(bq40z50)





set(BQ40Z50_SRC bq40z50.c)
set(INCLUDE_DIRS .)

add_library(bq40z50 STATIC
        ${BQ40Z50_SRC}
        )

target_include_directories(bq40z50 PUBLIC ${INCLUDE_DIRS})
target_link_libraries(bq40z50)


