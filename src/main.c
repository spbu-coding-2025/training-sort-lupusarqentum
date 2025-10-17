#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void merge(int64_t* dest, int64_t* src1, int64_t* src2, int64_t* src1_end, int64_t* src2_end) {
    while (src1 != src1_end && src2 != src2_end) {
        if (*src1 < *src2) {
            *dest = *src1;
            src1++;
        } else {
            *dest = *src2;
            src2++;
        }
        dest++;
    }
    while (src1 != src1_end) {
        *dest = *src1;
        src1++;
        dest++;
    }
    while (src2 != src2_end) {
        *dest = *src2;
        src2++;
        dest++;
    }
}

void merge_sort_internal(int64_t* array_start, int64_t* array_end,
                        int64_t* buffer_start, int64_t* buffer_end,
                        bool should_stay_in_buffer) {
    size_t count = buffer_end - buffer_start;
    if (count == 1) {
        if (should_stay_in_buffer) {
            buffer_start[0] = array_start[0];
        }
        return;
    }
    int64_t* array_mid = array_start + count / 2;
    int64_t* buffer_mid = buffer_start + count / 2;
    merge_sort_internal(
        array_start,
        array_mid,
        buffer_start,
        buffer_mid,
        should_stay_in_buffer == false
    );
    merge_sort_internal(
        array_mid,
        array_end,
        buffer_mid,
        buffer_end,
        should_stay_in_buffer == false
    );
    if (should_stay_in_buffer) {
        // Assuming merging from array to buffer...
        merge(
            buffer_start,
            array_start,
            array_mid,
            array_mid,
            array_end
        );
    } else {
        // Assuming merging from buffer to array...
        merge(
            array_start,
            buffer_start,
            buffer_mid,
            buffer_mid,
            buffer_end
        );
    }
}

void sort(int64_t* array, size_t count) {
    int64_t* buffer = malloc(count * sizeof(array[0]));
    merge_sort_internal(array, array + count, buffer, buffer + count, false);
    free(buffer);
}

int main() {
    size_t current_capacity = 0;
    size_t current_count = 0;
    int64_t* array = NULL;
    int64_t* reallocated_array = NULL;

    int64_t next;
    while (scanf("%ld", &next) == 1) {
        if (current_count == current_capacity) {
            typeof(current_capacity) increase1 = current_capacity * 3 / 2;
            typeof(current_capacity) increase2 = current_capacity + 1;
            current_capacity = increase1 > increase2 ? increase1 : increase2;
            reallocated_array = realloc(array, current_capacity * sizeof(array[0]));
            if (reallocated_array == NULL) {
                fprintf(stderr, "Failed to reallocate memory for the array!\n");
                return -1;
            }
            array = reallocated_array;
        }
        array[current_count] = next;
        current_count++;
    }
    reallocated_array = realloc(array, current_count * sizeof(array[0]));
    if (reallocated_array == NULL) {
        fprintf(stderr, "Failed to realloc()!\n");
        return -1;
    }
    array = reallocated_array;

    sort(array, current_count);
    for (size_t i = 0; i < current_count; ++i) {
        printf("%ld ", array[i]);
    }
    printf("\n");

    free(array);

    return 0;
}
