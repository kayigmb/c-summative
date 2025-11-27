#include <curl/curl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char url[256];
  int id;
} ThreadData;

// function to save data from curl
size_t save_data(void *data, size_t size, size_t count, void *file) {
  return fwrite(data, size, count, (FILE *)file);
}

// Extract website name from URL of your choice
void get_filename(char *url, char *filename) {
  char *start = url;
  if (strstr(url, "://")) {
    start = strstr(url, "://") + 3;
  }
  // Copy the domain name
  int i = 0;
  while (start[i] != '/' && start[i] != '\0' && i < 200) {
    filename[i] = start[i];
    i++;
  }
  filename[i] = '\0';
  // Add .txt extension to save the file data
  strcat(filename, ".txt");
}

// This function runs in each thread
void *download_page(void *arg) {
  ThreadData *data = (ThreadData *)arg;
  char filename[256];
  get_filename(data->url, filename);

  // Open file to save the webpage data got
  FILE *file = fopen(filename, "w");
  if (!file) {
    printf("Error: Can't create file %s\n", filename);
    return NULL;
  }

  // Setup curl to download the page as mentioned
  CURL *curl = curl_easy_init();
  if (!curl) {
    // if error show this
    printf("Error: Can't start download\n");
    fclose(file);
    return NULL;
  }

  // Tell curl what to download and where to save it
  curl_easy_setopt(curl, CURLOPT_URL, data->url);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, save_data);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
  CURLcode result = curl_easy_perform(curl);

  // verify if download worked
  if (result != CURLE_OK) {
    printf("Failed: %s\n", data->url);
  } else {
    printf("Success: %s -> %s\n", data->url, filename);
  }

  curl_easy_cleanup(curl);
  fclose(file);
  return NULL;
}

int main() {
  // Start curl library
  curl_global_init(CURL_GLOBAL_ALL);

  // Try to open urls.txt file
  FILE *url_file = fopen("url.txt", "r");
  if (!url_file) {
    printf("Error: Can't open urls.txt\n");
    printf("Please create a urls.txt file with one URL per line.\n");
    return 1;
  }

  // Create arrays for threads and data to run the searches
  ThreadData thread_data[30];
  int num_urls = 0;

  // Read URLs from file (max 30)
  while (num_urls < 30 &&
         fscanf(url_file, "%255s", thread_data[num_urls].url) == 1) {
    thread_data[num_urls].id = num_urls;
    num_urls++;
  }
  fclose(url_file);

  if (num_urls == 0) {
    printf("No URLs found in urls.txt\n");
    return 1;
  }

  printf("Found %d URLs. Starting downloads ->>\n\n", num_urls);

  pthread_t threads[30];

  // Start a new thread to download the url data
  for (int i = 0; i < num_urls; i++) {
    pthread_create(&threads[i], NULL, download_page, &thread_data[i]);
  }

  // Wait for all downloads to finish
  for (int i = 0; i < num_urls; i++) {
    pthread_join(threads[i], NULL);
  }

  // Clean up
  curl_global_cleanup();
  printf("\n--->>>All downloads complete\n");
  return 0;
}
