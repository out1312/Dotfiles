#ifndef CONFIG_H
#define CONFIG_H

// String used to delimit block outputs in the status.
#define DELIMITER "  "

// Maximum number of Unicode characters that a block can output.
#define MAX_BLOCK_OUTPUT_LENGTH 45

// Control whether blocks are clickable.
#define CLICKABLE_BLOCKS 0

// Control whether a leading delimiter should be prepended to the status.
#define LEADING_DELIMITER 0

// Control whether a trailing delimiter should be appended to the status.
#define TRAILING_DELIMITER 0

// Define blocks for the status feed as X(icon, cmd, interval, signal).
#define BLOCKS(X) \
    X("  󰕾 ", "amixer get Master | awk -F'[][]' '/%/ {print $2}' | head -n1", 1, 10) \
    X("|  󰣇 ", "echo \"$(upower -i /org/freedesktop/UPower/devices/battery_BAT1 | grep percentage | awk '{print $2}')\"", 60, 11) \
    X("|    ", "free -h | awk '/^Mem/ { print $3\"/\"$2 }' | sed s/i//g", 30, 12) \
    X("|  ", "printf \"%s %s \" \"$(LC_TIME=gl_ES.UTF-8 date '+%A, %-d %B,')\" \"$(LC_TIME=en_US.UTF-8 date '+%-I:%M %p')\"", 5, 13)

#endif  // CONFIG_H
