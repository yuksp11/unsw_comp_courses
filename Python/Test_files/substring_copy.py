def substring_copy(str, n):
    length_to_copy = 2
    # this is when the str only has 1 character
    if length_to_copy > len(str):
        length_to_copy = len(str)
    # this is to generate a new substring which will be having the length of 2 or 1
    # of the original string.
    # somewhat treating the original string as a list
    substr = str[:length_to_copy]

    # initialising result to be an empty string
    result = ""
    # adding the substrings onto eachother for as many times as n suggests
    for i in range(n):
        result = result + substr
    return result


print(substring_copy('abcdef', 2))
print(substring_copy('p', 3))

