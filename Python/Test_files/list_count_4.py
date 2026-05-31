def list_count_4(num):
    # initialising the count counter
    count = 0
    # a for loop to loop through every element in the list
    for n in num:
        # everytime we spot a number 4
        if n == 4:
            count += 1
    return count

print(list_count_4([1,4,6,7,4]))
print(list_count_4([1,4,6,4,7,4]))
