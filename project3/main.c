#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int id;
  char name[50];
  int age;
  char course[50];
  float grades[5];
  float gpa;
} StudentData;

StudentData *students = NULL;
int count = 0;

#define FILE_NAME "S.dat"

float calc_gpa(float g[]) {
  float sum = 0;
  for (int i = 0; i < 5; i++)
    sum += g[i];
  return sum / 5.0;
}

void save_file() {
  FILE *f = fopen(FILE_NAME, "wb");
  if (!f) {
    printf("Error saving file.\n");
    return;
  }
  fwrite(&count, sizeof(int), 1, f);
  fwrite(students, sizeof(StudentData), count, f);
  fclose(f);
}

void load_file() {
  FILE *f = fopen(FILE_NAME, "rb");
  if (!f)
    return;

  fread(&count, sizeof(int), 1, f);
  students = malloc(sizeof(StudentData) * count);
  if (!students && count > 0) {
    printf("Memory allocation failed.\n");
    count = 0;
    fclose(f);
    return;
  }
  fread(students, sizeof(StudentData), count, f);
  fclose(f);
}

int find_by_id(int id) {
  for (int i = 0; i < count; i++)
    if (students[i].id == id)
      return i;
  return -1;
}

void add_student() {
  StudentData new_student;
  printf("ID: ");
  scanf("%d", &new_student.id);

  if (find_by_id(new_student.id) != -1) {
    printf("ID already exists.\n");
    return;
  }

  printf("Name: ");
  getchar();
  fgets(new_student.name, 50, stdin);
  new_student.name[strcspn(new_student.name, "\n")] = 0;

  printf("Age: ");
  scanf("%d", &new_student.age);

  // Validate age
  if (new_student.age < 0 || new_student.age > 150) {
    printf("Invalid age.\n");
    return;
  }

  printf("Course: ");
  getchar();
  fgets(new_student.course, 50, stdin);
  new_student.course[strcspn(new_student.course, "\n")] = 0;

  printf("Enter 5 grades (0-100): ");
  for (int i = 0; i < 5; i++) {
    scanf("%f", &new_student.grades[i]);
    // Validate grades
    if (new_student.grades[i] < 0 || new_student.grades[i] > 100) {
      printf("Invalid grade. Must be between 0 and 100.\n");
      return;
    }
  }

  new_student.gpa = calc_gpa(new_student.grades);

  StudentData *temp = realloc(students, (count + 1) * sizeof(StudentData));
  if (!temp) {
    printf("Memory allocation failed.\n");
    return;
  }
  students = temp;
  students[count++] = new_student;

  save_file();
  printf("Student added successfully.\n");
}

void display_student(StudentData st) {
  printf("\nID: %d\nName: %s\nAge: %d\nCourse: %s\nGPA: %.2f\nGrades:", st.id,
         st.name, st.age, st.course, st.gpa);
  for (int i = 0; i < 5; i++)
    printf(" %.1f", st.grades[i]);
  printf("\n");
}

void display_all() {
  if (count == 0) {
    printf("No records.\n");
    return;
  }
  for (int i = 0; i < count; i++)
    display_student(students[i]);
}

void update_student() {
  int id;
  printf("Enter ID to update: ");
  scanf("%d", &id);
  int i = find_by_id(id);
  if (i == -1) {
    printf("Not found.\n");
    return;
  }

  printf("New Age: ");
  scanf("%d", &students[i].age);

  if (students[i].age < 0 || students[i].age > 150) {
    printf("Invalid age.\n");
    return;
  }

  printf("Enter 5 new grades (0-100): ");
  for (int j = 0; j < 5; j++) {
    scanf("%f", &students[i].grades[j]);
    if (students[i].grades[j] < 0 || students[i].grades[j] > 100) {
      printf("Invalid grade. Must be between 0 and 100.\n");
      return;
    }
  }
  students[i].gpa = calc_gpa(students[i].grades);

  save_file();
  printf("Updated successfully.\n");
}

void delete_student() {
  int id;
  printf("Enter ID to delete: ");
  scanf("%d", &id);
  int i = find_by_id(id);
  if (i == -1) {
    printf("Not found.\n");
    return;
  }

  for (int j = i; j < count - 1; j++)
    students[j] = students[j + 1];

  count--;

  if (count > 0) {
    StudentData *temp = realloc(students, count * sizeof(StudentData));
    if (temp)
      students = temp;
  } else {
    free(students);
    students = NULL;
  }

  save_file();
  printf("Deleted successfully.\n");
}

void search_by_name() {
  char name[50];
  printf("Enter name: ");
  getchar();
  fgets(name, 50, stdin);
  name[strcspn(name, "\n")] = 0;

  int found = 0;
  for (int i = 0; i < count; i++) {
    if (strstr(students[i].name, name)) {
      display_student(students[i]);
      found = 1;
    }
  }

  if (!found)
    printf("No students found with that name.\n");
}

void sort_by_gpa() {
  for (int i = 0; i < count - 1; i++)
    for (int j = i + 1; j < count; j++)
      if (students[j].gpa > students[i].gpa) {
        StudentData t = students[i];
        students[i] = students[j];
        students[j] = t;
      }
  printf("Sorted by GPA (descending).\n");
}

void sort_by_name() {
  for (int i = 0; i < count - 1; i++)
    for (int j = i + 1; j < count; j++)
      if (strcmp(students[j].name, students[i].name) < 0) {
        StudentData t = students[i];
        students[i] = students[j];
        students[j] = t;
      }
  printf("Sorted by Name (alphabetical).\n");
}

void class_stats() {
  if (count == 0) {
    printf("No students.\n");
    return;
  }

  float sum = 0;
  float max = students[0].gpa, min = students[0].gpa;

  for (int i = 0; i < count; i++) {
    float g = students[i].gpa;
    sum += g;
    if (g > max)
      max = g;
    if (g < min)
      min = g;
  }

  printf("\n===== CLASS STATISTICS =====\n");
  printf("Total Students: %d\n", count);
  printf("Class Average GPA: %.2f\n", sum / count);
  printf("Highest GPA: %.2f\n", max);
  printf("Lowest GPA: %.2f\n", min);
}

void top_n() {
  int n;
  printf("Top how many students? ");
  scanf("%d", &n);

  if (n <= 0) {
    printf("Invalid number.\n");
    return;
  }

  sort_by_gpa();
  printf("\n===== TOP %d STUDENTS =====\n", n);
  for (int i = 0; i < n && i < count; i++)
    display_student(students[i]);
}

void top_by_course() {
  char c[50];
  printf("Course: ");
  getchar();
  fgets(c, 50, stdin);
  c[strcspn(c, "\n")] = 0;

  float max_gpa = -1;
  StudentData *best = NULL;

  for (int i = 0; i < count; i++)
    if (strcmp(students[i].course, c) == 0 && students[i].gpa > max_gpa) {
      max_gpa = students[i].gpa;
      best = &students[i];
    }

  if (best) {
    printf("\n===== TOP STUDENT IN %s =====\n", c);
    display_student(*best);
  } else {
    printf("No students found in course '%s'.\n", c);
  }
}

void menu() {
  printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
  printf("1. Add Student\n");
  printf("2. Display All Students\n");
  printf("3. Update Student\n");
  printf("4. Delete Student\n");
  printf("5. Search by Name\n");
  printf("6. Sort by GPA\n");
  printf("7. Sort by Name\n");
  printf("8. Class Statistics\n");
  printf("9. Top N Students\n");
  printf("10. Top Student by Course\n");
  printf("11. Exit\n");
  printf("> ");
}

int main() {
  load_file();

  while (1) {
    int ch;
    menu();
    scanf("%d", &ch);

    switch (ch) {
    case 1:
      add_student();
      break;
    case 2:
      display_all();
      break;
    case 3:
      update_student();
      break;
    case 4:
      delete_student();
      break;
    case 5:
      search_by_name();
      break;
    case 6:
      sort_by_gpa();
      break;
    case 7:
      sort_by_name();
      break;
    case 8:
      class_stats();
      break;
    case 9:
      top_n();
      break;
    case 10:
      top_by_course();
      break;
    case 11:
      save_file();
      free(students);
      printf("Exiting. Data saved.\n");
      return 0;
    default:
      printf("Invalid choice. Try again.\n");
    }
  }
}
