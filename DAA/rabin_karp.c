#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 10000

// Naive String Matching
void naiveSearch(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);

    for (int i = 0; i <= n - m; i++) {
        int j;

        for (j = 0; j < m; j++) {
            if (text[i + j] != pattern[j])
                break;
        }

        if (j == m)
            printf("%d ", i);
    }
}

// Rabin-Karp Algorithm
void rabinKarp(char text[], char pattern[]) {
    int d = 256, q = 101;
    int n = strlen(text);
    int m = strlen(pattern);
    int h = 1, p = 0, t = 0;

    if (m > n)
        return;

    for (int i = 0; i < m - 1; i++)
        h = (h * d) % q;

    for (int i = 0; i < m; i++) {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }

    for (int i = 0; i <= n - m; i++) {
        if (p == t) {
            int j;

            for (j = 0; j < m; j++) {
                if (text[i + j] != pattern[j])
                    break;
            }

            if (j == m)
                printf("%d ", i);
        }

        if (i < n - m) {
            t = (d * (t - text[i] * h)
                + text[i + m]) % q;

            if (t < 0)
                t += q;
        }
    }
}

// KMP Algorithm
void computeLPS(char pattern[], int m, int lps[]) {
    int len = 0;
    int i = 1;

    lps[0] = 0;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        }
        else {
            if (len != 0)
                len = lps[len - 1];
            else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

void kmpSearch(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);
    int lps[MAX];

    if (m == 0 || m > n)
        return;

    computeLPS(pattern, m, lps);

    int i = 0, j = 0;

    while (i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {
            printf("%d ", i - j);
            j = lps[j - 1];
        }
        else if (i < n && text[i] != pattern[j]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }
}

// Main Function
int main() {
    char text[MAX], pattern[MAX];

    printf("Enter the text: ");
    fgets(text, MAX, stdin);
    text[strcspn(text, "\n")] = '\0';

    printf("Enter the pattern: ");
    fgets(pattern, MAX, stdin);
    pattern[strcspn(pattern, "\n")] = '\0';

    if (strlen(pattern) == 0) {
        printf("Pattern cannot be empty.\n");
        return 0;
    }

    clock_t start, end;
    double time_taken;

    printf("\n--- Naive String Matching ---\n");
    start = clock();
    naiveSearch(text, pattern);
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("\nExecution Time: %f seconds\n", time_taken);

    printf("\n--- Rabin-Karp Algorithm ---\n");
    start = clock();
    rabinKarp(text, pattern);
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("\nExecution Time: %f seconds\n", time_taken);

    printf("\n--- KMP Algorithm ---\n");
    start = clock();
    kmpSearch(text, pattern);
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("\nExecution Time: %f seconds\n", time_taken);

    return 0;
}