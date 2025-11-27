#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

float cpu_th = 80, mem_th = 80, disk_th = 80;
#define LOG "sys.log"

void log_message(const char *msg) {
  FILE *f = fopen(LOG, "a");
  if (!f)
    return;
  time_t t = time(NULL);
  char ts[64];
  strftime(ts, sizeof(ts), "%Y-%m-%d %H:%M:%S", localtime(&t));
  fprintf(f, "[%s] %s\n", ts, msg);
  fclose(f);
}

float get_cpu() {
  static long prev_idle = 0, prev_total = 0;
  FILE *f = fopen("/proc/stat", "r");
  if (!f)
    return -1;

  char cpu[10];
  long user, nice, sys, idle, iow, irq, sirq, steal, guest, gnice;

  if (fscanf(f, "%s %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld", cpu, &user, &nice,
             &sys, &idle, &iow, &irq, &sirq, &steal, &guest, &gnice) < 5) {
    fclose(f);
    return -1;
  }
  fclose(f);

  long idle_time = idle + iow;
  long active = user + nice + sys + irq + sirq + steal;
  long total = idle_time + active;

  long diff_total = total - prev_total;
  long diff_idle = idle_time - prev_idle;

  prev_total = total;
  prev_idle = idle_time;

  if (diff_total == 0)
    return 0;

  return (float)(diff_total - diff_idle) * 100 / diff_total;
}

float get_mem() {
  FILE *f = fopen("/proc/meminfo", "r");
  if (!f)
    return -1;

  long total = 0, available = 0;
  char key[32], unit[32];
  long value;

  while (fscanf(f, "%31s %ld %31s", key, &value, unit) != EOF) {
    if (strcmp(key, "MemTotal:") == 0)
      total = value;
    if (strcmp(key, "MemAvailable:") == 0)
      available = value;
  }
  fclose(f);

  if (total == 0)
    return -1;

  return (float)(total - available) * 100 / total;
}

float get_disk() {
  // Fixed for macOS/BSD compatibility
  FILE *f = popen("df -h / | tail -1 | awk '{print $5}' | sed 's/%//'", "r");
  if (!f)
    return -1;
  
  int percent;
  if (fscanf(f, "%d", &percent) != 1) {
    pclose(f);
    return -1;
  }
  
  pclose(f);
  return percent;
}

void show_status() {
  float cpu = get_cpu();
  float mem = get_mem();
  float disk = get_disk();

  printf("\nCPU: %.2f%% | MEM: %.2f%% | DISK: %.2f%%\n", cpu, mem, disk);

  char msg[200];
  sprintf(msg, "Status - CPU: %.2f%% MEM: %.2f%% DISK: %.2f%%", cpu, mem, disk);
  log_message(msg);

  printf("\nTop Processes:\n");
  system("ps -eo pid,comm,pcpu,pmem -r | head -10");
}

void check_alerts() {
  float cpu = get_cpu();
  float mem = get_mem();
  float disk = get_disk();
  char msg[200];

  if (cpu > cpu_th) {
    sprintf(msg, "ALERT: CPU at %.2f%%", cpu);
    log_message(msg);
    printf("%s\n", msg);
  }

  if (mem > mem_th) {
    sprintf(msg, "ALERT: Memory at %.2f%%", mem);
    log_message(msg);
    printf("%s\n", msg);
  }

  if (disk > disk_th) {
    sprintf(msg, "ALERT: Disk at %.2f%%", disk);
    log_message(msg);
    printf("%s\n", msg);
  }
}

void set_thresholds() {
  printf("CPU threshold: ");
  scanf("%f", &cpu_th);
  printf("Memory threshold: ");
  scanf("%f", &mem_th);
  printf("Disk threshold: ");
  scanf("%f", &disk_th);
  log_message("Thresholds updated");
  printf("Thresholds updated.\n");
}

void view_logs() {
  printf("\n--- System Logs ---\n");
  char cmd[100];
  sprintf(cmd, "cat %s 2>/dev/null || echo 'No logs found'", LOG);
  system(cmd);
}

void clear_logs() {
  FILE *f = fopen(LOG, "w");
  if (f) {
    fclose(f);
    printf("Logs cleared.\n");
  }
}

void start_monitoring() {
  printf("Monitoring started. Press CTRL+C to stop.\n\n");
  while (1) {
    check_alerts();
    sleep(3);
  }
}

void show_menu() {
  printf("\n--- System Monitor ---\n");
  printf("1. View Status\n");
  printf("2. Set Thresholds\n");
  printf("3. View Logs\n");
  printf("4. Clear Logs\n");
  printf("5. Start Monitoring\n");
  printf("6. Exit\n");
  printf("Choice: ");
}

int main() {
  int choice;

  get_cpu();
  sleep(1);

  while (1) {
    show_menu();
    scanf("%d", &choice);

    switch (choice) {
    case 1:
      show_status();
      break;
    case 2:
      set_thresholds();
      break;
    case 3:
      view_logs();
      break;
    case 4:
      clear_logs();
      break;
    case 5:
      start_monitoring();
      break;
    case 6:
      printf("Exiting.\n");
      return 0;
    default:
      printf("Invalid choice.\n");
    }
  }
}
