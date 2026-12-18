#include <stdio.h>
#include <syslog.h>
#include <fcntl.h>    // open() and the O_ flags
#include <unistd.h>   // write(), close()
#include <string.h>   // strlen(), strerror()
#include <errno.h>    // errno

int main(int argc, char *argv[])
{
    openlog(NULL, 0, LOG_USER);
    if (argc != 3)
    {
      syslog(LOG_ERR, "Invalid number of arguments: %d. Usage: writer <file> <string>", argc - 1);
      closelog();
      return 1;
    }
    const char *writefile = argv[1];
    const char *writestr = argv[2];

    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    int fd = open(writefile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        syslog(LOG_ERR, "Failed to open %s: %s", writefile, strerror(errno));
        closelog();
        return 1;
    }

    size_t len = strlen(writestr);
    ssize_t written = write(fd, writestr, len);
    if (written == -1) {
        syslog(LOG_ERR, "Failed to write to %s: %s", writefile, strerror(errno));
        close(fd);
        closelog();
        return 1;
    }
    if ((size_t)written != len) {
        syslog(LOG_ERR, "Partial write to %s: %zd of %zu bytes", writefile, written, len);
        close(fd);
        closelog();
        return 1;
    }

    if (close(fd) == -1) {
        syslog(LOG_ERR, "Failed to close %s: %s", writefile, strerror(errno));
        closelog();
        return 1;
    }

    closelog();
    return 0;
}
