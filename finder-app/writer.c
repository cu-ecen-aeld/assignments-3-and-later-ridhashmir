#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[]) {

    // Setup syslog with LOG_USER facility
    openlog("writer", LOG_PID, LOG_USER);

    // Validate argument count (expects program name + 2 arguments)
    if (argc != 3) {
        syslog(LOG_ERR, "Error: Missing arguments. Expected 2 args: <writefile> <writestr>");
        fprintf(stderr, "Usage: %s <writefile> <writestr>\n", argv[0]);
        closelog();
        return 1;
    }

    const char *writefile = argv[1];
    const char *writestr = argv[2];

    // log the write to attempt at LOG_DEBUG
    syslog(LOG_DEBUG, "Writting %s to %s", writestr, writefile);

    // Open file for writting (creates or overwrites)
    FILE *fp = fopen(writefile, "w");
    if (fp == NULL) {
        syslog(LOG_ERR, "Error: Failed to open file '%s': %s", writefile, strerror(errno));
        perror("Error opening file");
        closelog();
        return 1;
    }

    // Write the string followed by a newline to match echo behavior
    if (fprintf(fp, "%s\n", writestr) < 0) {
        syslog(LOG_ERR, "Error: Failed to write to file '%s': %s", writefile, strerror(errno));
        perror("Error writing to file");
        closelog();
        return 1;
    }

    // Clean up resources
    fclose(fp);
    closelog();

    return 0;
}