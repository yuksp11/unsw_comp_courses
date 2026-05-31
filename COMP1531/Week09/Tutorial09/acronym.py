def acro(input):
    '''
    s1 = s.split()
    l = []
    for i in s1:
        if(i != "and"):
            a = i[0]
            l.append(a)
    b = "".join(l)
    print(b.upper()) 
    '''
    '''
    acronym = "".join([word[0].upper() for word in name.split()])

    print(f"Its acronym is {acronym}")
    '''
    '''
    name = input("What is the name?")

    acronym = "".join([word[0].upper() for word in name.split()])

    print(f"Its acronym is {acronym}")
    '''
    words = input.split(" ")
    acronym = ""
    for word in words:
        acronym += word[0].upper()
    return acronym
    
if __name__ == '__main__':
    name = input("What is the name? ")
    print("It's acronym is " + acro(name) + ".")
