while ( row <= size ) {
        int column = 1;
        int asterisk = size;
        while ( column <= size ) {
            if ( row == column || row == asterisk ) {
            printf("array[col][row]");
            } else {
                printf("-");
            }
            column++;