#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  

#define INPUT_TXT_FILE  "input.txt"
#define OUTPUT_TXT_FILE "output.txt"
#define OUTPUT_BIN_FILE "output.bin"

void trim_newline(char *str);
double f(double x);
int read_input_file(const char *filename, double *x1, double *x2,
                    unsigned int *n, double *delta,
                    char *group, size_t group_size,
                    char *student, size_t student_size);
void write_table_to_stream(FILE *out, double x1, double x2,
                           unsigned int n, double delta);
int write_output_text_file(const char *filename, double x1, double x2,
                           unsigned int n, double delta,
                           const char *group, const char *student);
int write_output_binary_file(const char *filename, double x1,
                             unsigned int n, double delta);
int read_and_display_binary_file(const char *filename);
long get_file_size(const char *filename);

int main(void)
{
    double x1 = 0.0;             
    double x2 = 0.0;              
    unsigned int n = 0;           
    double delta = 0.0;           
    char group[64] = {0};        
    char student[128] = {0};      

    if (!read_input_file(INPUT_TXT_FILE, &x1, &x2, &n, &delta,
                         group, sizeof(group), student, sizeof(student))) {
        fprintf(stderr, "Error: failed to read input data from '%s'.\n", INPUT_TXT_FILE);
        return 1;
    }

    printf("=== Step 1-2: Data successfully read from '%s' ===\n", INPUT_TXT_FILE);
    printf("Group: %s | Student: %s\n\n", group, student);

    printf("=== Step 3: Function table (console preview) ===\n");
    write_table_to_stream(stdout, x1, x2, n, delta);
    printf("\n");

    if (!write_output_text_file(OUTPUT_TXT_FILE, x1, x2, n, delta, group, student)) {
        fprintf(stderr, "Error: failed to write text file '%s'.\n", OUTPUT_TXT_FILE);
        return 1;
    }
    printf("=== Step 4: Table and student info saved to '%s' ===\n", OUTPUT_TXT_FILE);

    if (!write_output_binary_file(OUTPUT_BIN_FILE, x1, n, delta)) {
        fprintf(stderr, "Error: failed to write binary file '%s'.\n", OUTPUT_BIN_FILE);
        return 1;
    }
    printf("=== Step 5: Binary data saved to '%s' ===\n\n", OUTPUT_BIN_FILE);

    long txt_size = get_file_size(OUTPUT_TXT_FILE);
    long bin_size = get_file_size(OUTPUT_BIN_FILE);
    printf("=== Step 6: File size comparison ===\n");
    printf("Text file   '%s': %ld bytes\n", OUTPUT_TXT_FILE, txt_size);
    printf("Binary file '%s': %ld bytes (expected: %zu + %u * 2 * %zu = %zu bytes)\n\n",
           OUTPUT_BIN_FILE, bin_size,
           sizeof(unsigned int), n, sizeof(double),
           sizeof(unsigned int) + (size_t)n * 2 * sizeof(double));

    printf("=== Step 7: Reading '%s' into dynamic array of size 2*N ===\n", OUTPUT_BIN_FILE);
    if (!read_and_display_binary_file(OUTPUT_BIN_FILE)) {
        fprintf(stderr, "Error: failed to read binary file '%s'.\n", OUTPUT_BIN_FILE);
        return 1;
    }

    return 0;
}

void trim_newline(char *str)
{
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[len - 1] = '\0';
        len--;
    }
}

double f(double x)
{
    return x * x * x - 3.0 * x * x - 6.0 * x + 8.0;
}

int read_input_file(const char *filename, double *x1, double *x2,
                    unsigned int *n, double *delta,
                    char *group, size_t group_size,
                    char *student, size_t student_size)
{
    FILE *fp = fopen(filename, "r"); 
    if (fp == NULL) {
        perror("fopen input.txt");
        return 0;
    }


    if (fscanf(fp, "%lf", x1) != 1 ||
        fscanf(fp, "%lf", x2) != 1 ||
        fscanf(fp, "%u", n) != 1 ||
        fscanf(fp, "%lf", delta) != 1) {
        fprintf(stderr, "Error: invalid numeric format in '%s'.\n", filename);
        fclose(fp);
        return 0;
    }

    int ch;
    while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
    }

    if (fgets(group, (int)group_size, fp) == NULL) {
        fprintf(stderr, "Error: missing group name in '%s'.\n", filename);
        fclose(fp);
        return 0;
    }
    trim_newline(group);

    if (fgets(student, (int)student_size, fp) == NULL) {
        fprintf(stderr, "Error: missing student name in '%s'.\n", filename);
        fclose(fp);
        return 0;
    }
    trim_newline(student);

    fclose(fp); 

    if (*n < 2 || *delta <= 0.0) {
        fprintf(stderr, "Error: N must be >= 2 and delta must be > 0.\n");
        return 0;
    }

    return 1;
}

void write_table_to_stream(FILE *out, double x1, double x2,
                           unsigned int n, double delta)
{
    fprintf(out, "X1=%.2lf,  X2=%.2lf,  delta=%.2lf\n\n", x1, x2, delta);
    fprintf(out, "*************************************************\n");
    fprintf(out, "*       N       *       X       *     F(X)      *\n");
    fprintf(out, "*************************************************\n");
    fprintf(out, "+---------------+---------------+---------------+\n");

    for (unsigned int i = 0; i < n; i++) {
        double x = x1 + (double)i * delta; 
        double fx = f(x);                  
        fprintf(out, "|%15u|%15.2lf|%15.2lf|\n", i + 1, x, fx);
        fprintf(out, "+---------------+---------------+---------------+\n");
    }
}

int write_output_text_file(const char *filename, double x1, double x2,
                           unsigned int n, double delta,
                           const char *group, const char *student)
{
    FILE *fp = fopen(filename, "w"); 
    if (fp == NULL) {
        perror("fopen output.txt");
        return 0;
    }

    write_table_to_stream(fp, x1, x2, n, delta);
    fprintf(fp, "Group: %s\n", group);
    fprintf(fp, "Student: %s\n", student);

    fclose(fp); 
    return 1;
}

int write_output_binary_file(const char *filename, double x1,
                             unsigned int n, double delta)
{
    FILE *fp = fopen(filename, "wb"); 
    if (fp == NULL) {
        perror("fopen output.bin (wb)");
        return 0;
    }

    if (fwrite(&n, sizeof(unsigned int), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    for (unsigned int i = 0; i < n; i++) {
        double x = x1 + (double)i * delta;
        double fx = f(x);
        if (fwrite(&x, sizeof(double), 1, fp) != 1 ||
            fwrite(&fx, sizeof(double), 1, fp) != 1) {
            fclose(fp);
            return 0;
        }
    }

    fclose(fp); 
    return 1;
}


int read_and_display_binary_file(const char *filename)
{
    FILE *fp = fopen(filename, "rb"); 
    if (fp == NULL) {
        perror("fopen output.bin (rb)");
        return 0;
    }

    unsigned int n_read = 0;

    if (fread(&n_read, sizeof(unsigned int), 1, fp) != 1 || n_read == 0) {
        fprintf(stderr, "Error: failed to read row count N from binary file.\n");
        fclose(fp);
        return 0;
    }


    size_t total_elements = (size_t)n_read * 2;
    double *data = (double *)malloc(total_elements * sizeof(double));
    if (data == NULL) {
        fprintf(stderr, "Error: memory allocation failed for %zu doubles.\n", total_elements);
        fclose(fp);
        return 0;
    }


    size_t items_read = fread(data, sizeof(double), total_elements, fp);
    fclose(fp); /* Закриття вхідного бінарного потоку */

    if (items_read != total_elements) {
        fprintf(stderr, "Error: expected %zu values, but read %zu.\n",
                total_elements, items_read);
        free(data);
        return 0;
    }


    printf("Number of rows read from binary file: N = %u\n\n", n_read);
    printf("*************************************************\n");
    printf("*       N       *       X       *     F(X)      *\n");
    printf("*************************************************\n");
    fprintf(stdout, "+---------------+---------------+---------------+\n");

    for (unsigned int i = 0; i < n_read; i++) {
        double x_val = data[2 * i];       
        double fx_val = data[2 * i + 1];  
        printf("|%15u|%15.2lf|%15.2lf|\n", i + 1, x_val, fx_val);
        printf("+---------------+---------------+---------------+\n");
    }


    free(data);
    data = NULL;

    return 1;
}


long get_file_size(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return -1L;
    }
    fseek(fp, 0L, SEEK_END); 
    long size = ftell(fp);   
    fclose(fp);
    return size;
}