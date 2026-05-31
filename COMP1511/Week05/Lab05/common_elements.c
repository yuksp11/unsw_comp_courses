// Find any elements that are the same in two arrays and make a new array with them
// copy all of the values in source1 which are also found in source2 into destination
// return the number of elements copied into destination
// by YUKTHA SRI PATHI (z5324137)

int common_elements(int length, int source1[length], int source2[length], int destination[length]) {
    int i = 0;
    int k = 0;
    while (i < length) {
        // for each element in the first array
        int j = 0;
        int found = 0;
        while (j < length && found == 0) {
            // checking all elements in the second array
            if (source1[i] == source2[j]) { // when a copy is found
                destination[k] = source1[i]; // to follow the order source1 elements
                k++;
                found = 1; 
            } 
            j++;
        }   
        i++;
    }
    return k; // return the number of elements
}

// You may optionally add a main function to test your common_elements function.
// It will not be marked.
// Only your common_elements function will be marked.