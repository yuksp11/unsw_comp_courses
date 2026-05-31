'''
Compute the average of only the positive elements in the list.
'''
def rainfall(integers):
    pos_integers = [x for x in integers if x > 0]

    # if positive integers list is empty (means no positive integers), returns None

    return sum(pos_integers) / len(pos_integers) if pos_integers else None

# Write tests here

