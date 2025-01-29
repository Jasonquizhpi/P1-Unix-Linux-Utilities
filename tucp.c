#include <stdio.h> // Standard I/O
#include <stdlib.h> // Standard Library
#include <string.h> // String Library
#include <sys/stat.h> // File Status
#include <unistd.h> //Functions read, write, close
#include <fcntl.h> // File Control

#define BUFFER_SIZE 1024 // Buffer Size

// function to check if a path is a directory
int is_directory(const char *path) { 
  struct stat statbuf; // File Status
  if (stat(path, &statbuf) != 0) { // Get File Status
    return 0; // Return 0 if file does not exist
  }
  return S_ISDIR(statbuf.st_mode); // Return 1 if file is a directory
}

//Function to copy a file
void copy_file(const char *src, const char *dest) {
  int src_fd, dest_fd; // File Descriptors
  char buffer[BUFFER_SIZE]; // Buffer
  ssize_t bytes_read, bytes_written; // Bytes Read and Written

  //open source file
  src_fd = open(src, O_RDONLY); // Open File for Reading
  if (src_fd < 0) { // Check if file opened successfully
    perror("Error opening source file"); // Print Error Message
    exit(EXIT_FAILURE); // Exit with Failure
  }

  //open destination file
  
}
