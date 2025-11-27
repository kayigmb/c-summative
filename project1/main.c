#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN 0
#define YELLOW 1
#define RED 2

#define MAX_INTERSECTIONS 2
#define MAX_LANES 2

// vh stands for vehicle
typedef struct {
  int l_id;
  int vh_waiting;
  int *vh_timestamps;
  int q_capacity;
  int c_signal;
  unsigned long g_duration;
  unsigned long y_duration;
  unsigned long red_duration;
  unsigned long last_signal_change;
} Lanes;

typedef struct {
  int i_id;
  Lanes lanes[MAX_LANES];
} Intersecs;

Intersecs intersections[MAX_INTERSECTIONS];

unsigned long get_current_time() {
  return (unsigned long)(clock() * 1000 / CLOCKS_PER_SEC);
}

void add_vehicle_to_lane(Lanes *lane) {
  lane->q_capacity++;
  lane->vh_timestamps =
      realloc(lane->vh_timestamps, lane->q_capacity * sizeof(int));
  if (!lane->vh_timestamps) {
    printf("Memory allocation failed!\n");
    exit(1);
  }
  lane->vh_timestamps[lane->q_capacity - 1] = get_current_time();
  lane->vh_waiting++;
}

void clear_vehicle_queue(Lanes *lane) {
  free(lane->vh_timestamps);
  lane->vh_timestamps = NULL;
  lane->q_capacity = 0;
  lane->vh_waiting = 0;
}

void update_traffic_signal(Lanes *lane) {
  unsigned long current_time = get_current_time();
  lane->g_duration = 3000 + (lane->vh_waiting * 1000);
  lane->red_duration = 3000 + (lane->vh_waiting * 500);
  unsigned long time_elapsed = current_time - lane->last_signal_change;

  switch (lane->c_signal) {
  case GREEN:
    if (time_elapsed > lane->g_duration) {
      lane->c_signal = YELLOW;
      lane->last_signal_change = current_time;
    }
    break;
  case YELLOW:
    if (time_elapsed > lane->y_duration) {
      lane->c_signal = RED;
      lane->last_signal_change = current_time;
    }
    break;
  case RED:
    if (time_elapsed > lane->red_duration) {
      lane->c_signal = GREEN;
      lane->last_signal_change = current_time;
      clear_vehicle_queue(lane);
    }
    break;
  default:
    printf("Invalid signal state!\n");
  }
}

void log_traffic_data(Lanes *lane) {
  FILE *log_file = fopen("traffic_log.txt", "a");
  if (!log_file)
    return;

  const char *signal_name;
  switch (lane->c_signal) {
  case GREEN:
    signal_name = "GREEN";
    break;
  case YELLOW:
    signal_name = "YELLOW";
    break;
  case RED:
    signal_name = "RED";
    break;
  default:
    signal_name = "UNKNOWN";
    break;
  }

  fprintf(log_file, "Lane %d | Vehicles: %d | Signal: %s | Time: %lu\n",
          lane->l_id, lane->vh_waiting, signal_name, get_current_time());

  fclose(log_file);
}

void simulate_vehicle_arrival() {
  for (int i = 0; i < MAX_INTERSECTIONS; i++) {
    for (int j = 0; j < MAX_LANES; j++) {
      if (rand() % 5 == 0) {
        add_vehicle_to_lane(&intersections[i].lanes[j]);
      }
    }
  }
}

// Menu
void show_menu() {
  printf("\n--- SMART TRAFFIC CONTROL ---\n");
  printf("1. Show Signals\n");
  printf("2. Show Traffic Statistics\n");
  printf("3. Add Vehicle manually\n");
  printf("4. Emergency Override GREEN\n");
  printf("5. Exit\n");
  printf("Choose option: ");
}

void display_all_signals() {
  printf("\n--- CURRENT SIGNAL STATES ---\n");
  for (int i = 0; i < MAX_INTERSECTIONS; i++) {
    printf("Intersection %d:\n", i);
    for (int j = 0; j < MAX_LANES; j++) {
      Lanes *lane = &intersections[i].lanes[j];
      const char *signal_color;
      switch (lane->c_signal) {
      case GREEN:
        signal_color = "GREEN";
        break;
      case YELLOW:
        signal_color = "YELLOW";
        break;
      case RED:
        signal_color = "RED";
        break;
      default:
        signal_color = "UNKNOWN";
        break;
      }
      printf("  Lane %d: %s | Vehicles Waiting: %d\n", lane->l_id, signal_color,
             lane->vh_waiting);
    }
  }
}

void display_traffic_statistics() {
  FILE *log_file = fopen("traffic_log.txt", "r");
  if (!log_file) {
    printf("No traffic log found.\n");
    return;
  }
  printf("\n--- TRAFFIC LOG ---\n");
  char line[256];
  while (fgets(line, sizeof(line), log_file)) {
    printf("%s", line);
  }
  fclose(log_file);
}

void manually_add_vehicle() {
  int intersection, lane;
  printf("Enter intersection number (0-%d): ", MAX_INTERSECTIONS - 1);
  scanf("%d", &intersection);
  printf("Enter lane number (0-%d): ", MAX_LANES - 1);
  scanf("%d", &lane);
  if (intersection < 0 || intersection >= MAX_INTERSECTIONS || lane < 0 ||
      lane >= MAX_LANES) {
    printf("Invalid selection!\n");
    return;
  }
  add_vehicle_to_lane(&intersections[intersection].lanes[lane]);
  printf("Vehicle added to Intersection %d, Lane %d\n", intersection, lane);
}

// Force override the green lights
void emergency_override() {
  int intersection, lane;
  printf("Enter intersection number (0-%d): ", MAX_INTERSECTIONS - 1);
  scanf("%d", &intersection);
  printf("Enter lane number (0-%d): ", MAX_LANES - 1);
  scanf("%d", &lane);
  if (intersection < 0 || intersection >= MAX_INTERSECTIONS || lane < 0 ||
      lane >= MAX_LANES) {
    printf("Invalid selection!\n");
    return;
  }
  intersections[intersection].lanes[lane].c_signal = GREEN;
  intersections[intersection].lanes[lane].last_signal_change =
      get_current_time();
  printf("Emergency override: Intersection %d, Lane %d forced to GREEN\n",
         intersection, lane);
}

void initialize_system() {
  srand(time(NULL)); // Initialize random seed
  for (int i = 0; i < MAX_INTERSECTIONS; i++) {
    intersections[i].i_id = i;
    for (int j = 0; j < MAX_LANES; j++) {
      Lanes *lane = &intersections[i].lanes[j];
      lane->l_id = j;
      lane->vh_timestamps = NULL;
      lane->vh_waiting = 0;
      lane->q_capacity = 0;
      lane->c_signal = RED;
      lane->g_duration = 3000;
      lane->y_duration = 2000;
      lane->red_duration = 3000;
      lane->last_signal_change = get_current_time();
    }
  }
  printf("Traffic Control System Initialized\n");
}

int main() {
  initialize_system();
  int user_choice;

  while (1) {
    simulate_vehicle_arrival();

    for (int i = 0; i < MAX_INTERSECTIONS; i++) {
      for (int j = 0; j < MAX_LANES; j++) {
        update_traffic_signal(&intersections[i].lanes[j]);
        log_traffic_data(&intersections[i].lanes[j]);
      }
    }

    show_menu();
    scanf("%d", &user_choice);

    switch (user_choice) {
    case 1:
      display_all_signals();
      break;
    case 2:
      display_traffic_statistics();
      break;
    case 3:
      manually_add_vehicle();
      break;
    case 4:
      emergency_override();
      break;
    case 5:
      for (int i = 0; i < MAX_INTERSECTIONS; i++) {
        for (int j = 0; j < MAX_LANES; j++) {
          clear_vehicle_queue(&intersections[i].lanes[j]);
        }
      }
      printf("Exiting Traffic System!\n");
      return 0;
    default:
      printf("Invalid choice! Please try again.\n");
    }
  }
}
