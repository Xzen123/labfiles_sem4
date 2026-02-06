import random as rd 
import time as t 
def partition_standard(arr, low, high):
    pivot = arr[high]
    i = low - 1
    for j in range(low, high):
        if arr[j] <= pivot:
            i += 1
            arr[i], arr[j] = arr[j], arr[i]
    arr[i + 1], arr[high] = arr[high], arr[i + 1]
    return i + 1

def partition_random(arr, low, high):
    pivot_index = rd.randint(low, high)
    arr[pivot_index], arr[high] = arr[high], arr[pivot_index]
    pivot = arr[high]
    i = low - 1
    for j in range(low, high):
        if arr[j] <= pivot:
            i += 1
            arr[i], arr[j] = arr[j], arr[i]
    arr[i + 1], arr[high] = arr[high], arr[i + 1]
    return i + 1

def quick_sort_standard(arr, low, high):
    if low < high:
        p = partition_standard(arr, low, high)
        quick_sort_standard(arr, low, p - 1)
        quick_sort_standard(arr, p + 1, high)

def quick_sort_random(arr, low, high):
    if low < high:
        p = partition_random(arr, low, high)
        quick_sort_random(arr, low, p - 1)
        quick_sort_random(arr, p + 1, high)
size = 10000
iterations = 500
standard_times = []
random_times = []
print(f"Input Size: {size}, Iterations: {iterations}\n")
print(f"{'Iteration':<12} {'quicksort':<15} {'Randomized':<15}")

for i in range(1, iterations + 1):
    test_arr = [rd.randint(1, 10000) for _ in range(size)]
    arr1 = test_arr.copy()
    start = t.time()
    quick_sort_standard(arr1, 0, len(arr1) - 1)
    std_time = t.time() - start
    standard_times.append(std_time)
    
    
    arr2 = test_arr.copy()
    start = t.time()
    quick_sort_random(arr2, 0, len(arr2) - 1)
    rand_time = t.time() - start
    random_times.append(rand_time)
    
    print(f"{i:<12} {std_time:<15.6f} {rand_time:<15.6f}")


avg_standard = sum(standard_times) / len(standard_times)
avg_random = sum(random_times) / len(random_times)

print("\n")
print(f"{'Average':<12} {avg_standard:<15.6f} {avg_random:<15.6f}")
print(f"\nQuicksort Average: {avg_standard:.6f} seconds")
print(f"Randomized Quicksort Average: {avg_random:.6f} seconds")
lesstime = max(avg_standard, avg_random)
moretime = min(avg_standard, avg_random)
print(f"\nSlower Algorithm: {lesstime:.6f} seconds")
print(f"Faster Algorithm: {moretime:.6f} seconds")