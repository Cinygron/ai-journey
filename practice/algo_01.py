def bubble_sort(arr):
    n = len(arr)
    for i in range(n - 1):
        for j in range(n - 1 - i):
            if arr[j] > arr[j + 1]:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]
    return arr


def binary_search(arr, target):
    left, right = 0, len(arr) - 1
    while left <= right:
        mid = (left + right) // 2
        if arr[mid] == target:
            return mid
        elif arr[mid] < target:
            left = mid + 1
        else:
            right = mid - 1
    return -1


def fact(n):
    if n == 0:
        return 1
    return n * fact(n - 1)


def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)


def lower_bound(arr, target):
    left, right = 0, len(arr)
    while left < right:
        mid = (left + right) // 2
        if arr[mid] < target:
            left = mid + 1
        else:
            right = mid
    return left


if __name__ == "__main__":
    print(bubble_sort([3, 1, 2]))
    print(binary_search([1, 3, 5, 7, 9], 7))
    print(fact(5))
    print(sum_to(100))
    print(lower_bound([1, 2, 2, 2, 3], 2))
