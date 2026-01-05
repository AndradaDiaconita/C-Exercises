#include "aggregate.h"
#include "singular.h"

int main(int argc, char* argv[]) {
    // Check command-line arguments
    if (argc < 2) {
        printf("Usage: mathpipe <function> [options]\n");
        return 1;
    }

    // Parse command-line arguments
    char* function = argv[1];
    int rowSize = 0;
    int precision = 6;

    for (int i = 2; i < argc; i++) {
        if (strncmp(argv[i], "-size=", 6) == 0) {
            rowSize = atoi(argv[i] + 6);
        } else if (strncmp(argv[i], "-prec=", 6) == 0) {
            precision = atoi(argv[i] + 6);
        }
    }

    // Allocate memory for jagged array
    double** jaggedArray = (double**)malloc(rowSize * sizeof(double*));

    // Read jagged array from standard input
    int currentRow = 0;
    char line[256];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (line[0] == '\n') {
            continue; // Skip empty lines
        }

        // Allocate memory for row
        jaggedArray[currentRow] = (double*)malloc(rowSize * sizeof(double));

        // Tokenize line and store values in row
        char* token = strtok(line, " ");
        int currentColumn = 0;
        while (token != NULL && currentColumn < rowSize) {
            jaggedArray[currentRow][currentColumn] = atof(token);
            token = strtok(NULL, " ");
            currentColumn++;
        }

        currentRow++;
    }

    // Process each row
    for (int i = 0; i < currentRow; i++) {
        double* row = jaggedArray[i];

        // Print the original row
        printf("Original: ");
        print(row, rowSize);

        // Shift the values
        shift(row, rowSize, 1.0);

        // Print the shifted row
        printf("Shifted: ");
        print(row, rowSize);

        // Filter the row
        size_t filteredSize = filter(row, rowSize, GREATER, 5.0);

        // Print the filtered row
        printf("Filtered: ");
        print(row, filteredSize);

        // Aggregate the row
        double result = aggregate(function, row, filteredSize);

        // Print the aggregated result
        printf("Result: %.*f\n\n", precision, result);
    }

    // Deallocate the memory
    for (int i = 0; i < currentRow; i++) {
        free(jaggedArray[i]);
    }
    free(jaggedArray);

    return 0;
}

