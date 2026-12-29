#include <stdio.h>
#include <stdlib.h>
#include "../../src/lib/MaterialSamplers.h"

static int failures;
static int checks;

#define CHECK_EQ(expected, actual) do { \
    int e_ = (expected); int a_ = (actual); ++checks; \
    if (e_ != a_) { \
        fprintf(stderr, "FAIL %s:%d: expected %d, got %d\n", __FILE__, __LINE__, e_, a_); \
        ++failures; \
    } \
} while (0)

static void test_reuse_and_compaction(void)
{
    fw_material_sampler_map map = {0};
    CHECK_EQ(0, fw_material_sampler_map_index(&map, FW_MATERIAL_SAMPLER_2D_CAPACITY, 7));
    CHECK_EQ(0, fw_material_sampler_map_index(&map, FW_MATERIAL_SAMPLER_2D_CAPACITY, 7));
    CHECK_EQ(1, fw_material_sampler_map_index(&map, FW_MATERIAL_SAMPLER_2D_CAPACITY, 3));
    CHECK_EQ(2, fw_material_sampler_map_index(&map, FW_MATERIAL_SAMPLER_2D_CAPACITY, 11));
    CHECK_EQ(3, map.count);
    CHECK_EQ(7, fw_material_sampler_map_unit(&map, FW_MATERIAL_SAMPLER_2D_CAPACITY, 0));
    CHECK_EQ(3, fw_material_sampler_map_unit(&map, FW_MATERIAL_SAMPLER_2D_CAPACITY, 1));
    CHECK_EQ(11, fw_material_sampler_map_unit(&map, FW_MATERIAL_SAMPLER_2D_CAPACITY, 2));
}

static void test_separate_sampler_namespaces(void)
{
    fw_material_sampler_maps maps = {0};
    CHECK_EQ(0, fw_material_sampler_map_index(&maps.texture2d,
        FW_MATERIAL_SAMPLER_2D_CAPACITY, 5));
    CHECK_EQ(0, fw_material_sampler_map_index(&maps.cube,
        FW_MATERIAL_SAMPLER_CUBE_CAPACITY, 5));
    CHECK_EQ(1, fw_material_sampler_map_index(&maps.texture2d,
        FW_MATERIAL_SAMPLER_2D_CAPACITY, 9));
    CHECK_EQ(1, fw_material_sampler_map_index(&maps.cube,
        FW_MATERIAL_SAMPLER_CUBE_CAPACITY, 9));
    CHECK_EQ(2, maps.texture2d.count);
    CHECK_EQ(2, maps.cube.count);
}

static void test_reset_between_shapes(void)
{
    fw_material_sampler_maps maps = {0};
    CHECK_EQ(0, fw_material_sampler_map_index(&maps.texture2d,
        FW_MATERIAL_SAMPLER_2D_CAPACITY, 12));
    CHECK_EQ(0, fw_material_sampler_map_index(&maps.cube,
        FW_MATERIAL_SAMPLER_CUBE_CAPACITY, 4));
    fw_material_sampler_maps_reset(&maps);
    CHECK_EQ(0, maps.texture2d.count);
    CHECK_EQ(0, maps.cube.count);
    CHECK_EQ(0, fw_material_sampler_map_index(&maps.texture2d,
        FW_MATERIAL_SAMPLER_2D_CAPACITY, 2));
    CHECK_EQ(0, fw_material_sampler_map_index(&maps.cube,
        FW_MATERIAL_SAMPLER_CUBE_CAPACITY, 6));
    CHECK_EQ(2, fw_material_sampler_map_unit(&maps.texture2d,
        FW_MATERIAL_SAMPLER_2D_CAPACITY, 0));
    CHECK_EQ(6, fw_material_sampler_map_unit(&maps.cube,
        FW_MATERIAL_SAMPLER_CUBE_CAPACITY, 0));
}

static void test_capacity_and_invalid_values(void)
{
    fw_material_sampler_map map = {0};
    int i;
    for (i = 0; i < FW_MATERIAL_SAMPLER_CUBE_CAPACITY; ++i)
        CHECK_EQ(i, fw_material_sampler_map_index(&map,
            FW_MATERIAL_SAMPLER_CUBE_CAPACITY, 100 + i));
    CHECK_EQ(-1, fw_material_sampler_map_index(&map,
        FW_MATERIAL_SAMPLER_CUBE_CAPACITY, 999));
    CHECK_EQ(FW_MATERIAL_SAMPLER_CUBE_CAPACITY, map.count);
    CHECK_EQ(-1, fw_material_sampler_map_index(&map,
        FW_MATERIAL_SAMPLER_CUBE_CAPACITY, -1));
    CHECK_EQ(-1, fw_material_sampler_map_unit(&map,
        FW_MATERIAL_SAMPLER_CUBE_CAPACITY, -1));
    CHECK_EQ(-1, fw_material_sampler_map_unit(&map,
        FW_MATERIAL_SAMPLER_CUBE_CAPACITY, FW_MATERIAL_SAMPLER_CUBE_CAPACITY));
}

static void test_2d_capacity(void)
{
    fw_material_sampler_map map = {0};
    int i;
    for (i = 0; i < FW_MATERIAL_SAMPLER_2D_CAPACITY; ++i)
        CHECK_EQ(i, fw_material_sampler_map_index(&map,
            FW_MATERIAL_SAMPLER_2D_CAPACITY, i + 1));
    CHECK_EQ(-1, fw_material_sampler_map_index(&map,
        FW_MATERIAL_SAMPLER_2D_CAPACITY, 999));
    CHECK_EQ(FW_MATERIAL_SAMPLER_2D_CAPACITY, map.count);
}

int main(void)
{
    test_reuse_and_compaction();
    test_separate_sampler_namespaces();
    test_reset_between_shapes();
    test_capacity_and_invalid_values();
    test_2d_capacity();
    if (failures) {
        fprintf(stderr, "%d/%d checks failed\n", failures, checks);
        return EXIT_FAILURE;
    }
    printf("PASS: %d material sampler checks\n", checks);
    return EXIT_SUCCESS;
}
