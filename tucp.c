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
  dest_fd = open (dest, O_WRONLY | O_CREAT, 0644); // open file for write only, create if it does not exist, set permissions to 0644, rw-r--r--
  if (dest_fd < 0) { // Check if file opened successfully
    perror("Error opening destination file"); // Print Error Message
    close(src_fd); // Close Source File
    exit(EXIT_FAILURE); // Exit with Failure
  }

  while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) { // while there are bytes to read from source file 
    bytes_written = write(dest_fd, buffer, (ssize_t) bytes_read); // write bytes read to destination file
    if (bytes_written != bytes_read) { // if bytes read and written are not equal
      perror("Error writing to destination file"); // Print Error Message
      close(src_fd); // Close Source File
      close(dest_fd); // Close Destination File
      exit(EXIT_FAILURE); // Exit with Failure
    }
  }
  //close files
  close(src_fd); // Close Source File
  close(dest_fd); // Close Destination File
}

int main(int argc, char *argv[]) { // Main Function
  
}
