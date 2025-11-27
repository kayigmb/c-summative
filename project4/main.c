#include <stdio.h>
#include <stdlib.h>

// d stands for dataset
int *d = NULL;
int d_size = 0;

// Comparison functions for sorting
int compare_asc(const void *a, const void *b) {
  return (*(int *)a - *(int *)b);
}

int compare_desc(const void *a, const void *b) {
  return (*(int *)b - *(int *)a);
}

// Math operations
int calc_sum(int *arr, int n) {
  int total = 0;
  for (int i = 0; i < n; i++)
    total += arr[i];
  return total;
}

float calc_avg(int *arr, int n) { return (float)calc_sum(arr, n) / n; }

int find_max(int *arr, int n) {
  int max = arr[0];
  for (int i = 1; i < n; i++)
    if (arr[i] > max)
      max = arr[i];
  return max;
}

int find_min(int *arr, int n) {
  int min = arr[0];
  for (int i = 1; i < n; i++)
    if (arr[i] < min)
      min = arr[i];
  return min;
}

int search(int *arr, int n, int val) {
  for (int i = 0; i < n; i++)
    if (arr[i] == val)
      return i;
  return -1;
}

// Data management
void input_data() {
  printf("\nHow many numbers? ");
  scanf("%d", &d_size);
  d = malloc(d_size * sizeof(int));
  printf("Enter %d numbers:\n", d_size);
  for (int i = 0; i < d_size; i++) {
    printf(" [%d]: ", i);
    scanf("%d", &d[i]);
  }
}

void show_data() {
  if (d_size == 0) {
    printf("\nDataset empty.\n");
    return;
  }
  printf("\nData: ");
  for (int i = 0; i < d_size; i++)
    printf("%d ", d[i]);
  printf("\n");
}

void add_value() {
  int val;
  printf("\nValue to add: ");
  scanf("%d", &val);
  d = realloc(d, (d_size + 1) * sizeof(int));
  d[d_size++] = val;
}

void modify_value() {
  if (d_size == 0) {
    printf("\nDataset empty.\n");
    return;
  }
  int idx;
  printf("\nIndex (0-%d): ", d_size - 1);
  scanf("%d", &idx);
  if (idx < 0 || idx >= d_size) {
    printf("Invalid.\n");
    return;
  }
  printf("New value: ");
  scanf("%d", &d[idx]);
}

void delete_value() {
  if (d_size == 0) {
    printf("\nDataset empty.\n");
    return;
  }
  int idx;
  printf("\nIndex (0-%d): ", d_size - 1);
  scanf("%d", &idx);
  if (idx < 0 || idx >= d_size) {
    printf("Invalid.\n");
    return;
  }
  for (int i = idx; i < d_size - 1; i++)
    d[i] = d[i + 1];
  d_size--;
  d = realloc(d, d_size * sizeof(int));
}

void sort_data(int order) {
  if (d_size == 0) {
    printf("\nDataset empty.\n");
    return;
  }
  qsort(d, d_size, sizeof(int), order == 1 ? compare_asc : compare_desc);
  printf("Sorted.\n");
}

void save_file() {
  if (d_size == 0) {
    printf("\nDataset empty.\n");
    return;
  }
  char name[50];
  printf("\nFilename: ");
  scanf("%s", name);
  FILE *f = fopen(name, "w");
  if (!f) {
    printf("Error.\n");
    return;
  }
  for (int i = 0; i < d_size; i++)
    fprintf(f, "%d ", d[i]);
  fclose(f);
  printf("Saved.\n");
}

void load_file() {
  char name[50];
  printf("\nFilename: ");
  scanf("%s", name);
  FILE *f = fopen(name, "r");
  if (!f) {
    printf("Error.\n");
    return;
  }
  free(d);
  d = NULL;
  d_size = 0;
  int temp;
  while (fscanf(f, "%d", &temp) != EOF) {
    d = realloc(d, (d_size + 1) * sizeof(int));
    d[d_size++] = temp;
  }
  fclose(f);
  printf("Loaded %d values.\n", d_size);
}

void menu() {
    printf("\n---->> Math Engine <<----\n");
    printf("1. Input\n");
    printf("2. Show\n");
    printf("3. Add\n");
    printf("4. Modify\n");
    printf("5. Delete\n");
    printf("6. Sum\n");
    printf("7. Avg\n");
    printf("8. Max\n");
    printf("9. Min\n");
    printf("10. Search\n");
    printf("11. Sort Asc\n");
    printf("12. Sort Desc\n");
    printf("13. Load\n");
    printf("14. Save\n");
    printf("15. Exit\n");
    printf("Choice: ");
}

int main() {
  int choice;
  while (1) {
    menu();
    scanf("%d", &choice);

    switch (choice) {
    case 1:
      input_data();
      break;
    case 2:
      show_data();
      break;
    case 3:
      add_value();
      break;
    case 4:
      modify_value();
      break;
    case 5:
      delete_value();
      break;
    case 6:
      if (d_size == 0)
        printf("\nEmpty.\n");
      else
        printf("\nSum = %d\n", calc_sum(d, d_size));
      break;
    case 7:
      if (d_size == 0)
        printf("\nEmpty.\n");
      else
        printf("\nAvg = %.2f\n", calc_avg(d, d_size));
      break;
    case 8:
      if (d_size == 0)
        printf("\nEmpty.\n");
      else
        printf("\nMax = %d\n", find_max(d, d_size));
      break;
    case 9:
      if (d_size == 0)
        printf("\nEmpty.\n");
      else
        printf("\nMin = %d\n", find_min(d, d_size));
      break;
    case 10:
      if (d_size == 0)
        printf("\nEmpty.\n");
      else {
        int val;
        printf("\nSearch: ");
        scanf("%d", &val);
        int pos = search(d, d_size, val);
        if (pos == -1)
          printf("Not found.\n");
        else
          printf("At index %d\n", pos);
      }
      break;
    case 11:
      sort_data(1);
      break;
    case 12:
      sort_data(2);
      break;
    case 13:
      load_file();
      break;
    case 14:
      save_file();
      break;
    case 15:
      free(d);
      return 0;
      break;
    default:
      printf("Invalid.\n");
    }
  }
}
