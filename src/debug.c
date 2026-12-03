#include "debug.h"
#include "raylib.h"
#include "defines.h"

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER
#include <windows.h>
#include <psapi.h>
#else
#include <unistd.h>
#endif

#define OVERLAY_X 10
#define OVERLAY_TOP_Y 10
#define OVERLAY_LINE_HEIGHT 24
#define OVERLAY_FONT_SIZE 20
#define CPU_SAMPLE_SECONDS 1.0

static float previous_player_x = 0.0f;
static float previous_player_y = 0.0f;
static bool has_previous_player_position = false;

static double previous_cpu_seconds = 0.0;
static double previous_wall_seconds = 0.0;
static float shown_cpu_percent = 0.0f;

static void draw_overlay_line(const char *text, int *next_y){
    DrawText(text, OVERLAY_X, *next_y, OVERLAY_FONT_SIZE, BLACK);
    *next_y += OVERLAY_LINE_HEIGHT;
}

#ifdef _WIN32
static float process_ram_percent(void){
    PROCESS_MEMORY_COUNTERS counters = {0};
    MEMORYSTATUSEX memory = {0};

    counters.cb = sizeof(counters);
    memory.dwLength = sizeof(memory);
    GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters));
    GlobalMemoryStatusEx(&memory);

    return (float)counters.WorkingSetSize / (float)memory.ullTotalPhys * 100.0f;
}
#else

//Reads the number after field_name (e.g. "MemTotal:") from a /proc file, in kB
static unsigned long long read_kb_field(const char *path, const char *field_name){
    unsigned long long kilobytes = 0;
    char line[256];
    FILE *file = fopen(path, "r");

    if (file == NULL) {
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        if (strncmp(line, field_name, strlen(field_name)) == 0) {
            sscanf(line + strlen(field_name), "%llu", &kilobytes);
            break;
        }
    }

    fclose(file);
    return kilobytes;
}

static float process_ram_percent(void){
    unsigned long long used_kb = read_kb_field("/proc/self/status", "VmRSS:");
    unsigned long long total_kb = read_kb_field("/proc/meminfo", "MemTotal:");

    if (total_kb == 0) {
        return 0.0f;
    }

    return (float)used_kb / (float)total_kb * 100.0f;
}
#endif

#ifdef _WIN32
static double process_cpu_seconds(void){
    FILETIME creation_time;
    FILETIME exit_time;
    FILETIME kernel_time;
    FILETIME user_time;
    unsigned long long kernel_100ns = 0;
    unsigned long long user_100ns = 0;

    GetProcessTimes(GetCurrentProcess(), &creation_time, &exit_time, &kernel_time, &user_time);

    kernel_100ns = ((unsigned long long)kernel_time.dwHighDateTime << 32) | kernel_time.dwLowDateTime;
    user_100ns = ((unsigned long long)user_time.dwHighDateTime << 32) | user_time.dwLowDateTime;

    return (double)(kernel_100ns + user_100ns) / 10000000.0;
}
#else

//Reads utime and stime from /proc/self/stat and returns their sum in seconds
static double process_cpu_seconds(void){
    unsigned long long user_ticks = 0;
    unsigned long long system_ticks = 0;
    char stat_line[1024] = "";
    char *after_name = NULL;
    FILE *file = fopen("/proc/self/stat", "r");

    if (file == NULL) {
        return 0.0;
    }

    fgets(stat_line, sizeof(stat_line), file);
    fclose(file);

    //The name in parentheses can contain spaces, so parse from its last ')'
    after_name = strrchr(stat_line, ')');

    if (after_name == NULL) {
        return 0.0;
    }

    //Fields after ')' start at field 3, so utime (14) and stime (15) come after 11 skipped fields
    sscanf(after_name + 1, " %*c %*d %*d %*d %*d %*d %*u %*u %*u %*u %*u %llu %llu", &user_ticks, &system_ticks);

    return (double)(user_ticks + system_ticks) / (double)sysconf(_SC_CLK_TCK);
}
#endif

static float process_cpu_percent(void){
    double wall_seconds = GetTime();
    double wall_delta = wall_seconds - previous_wall_seconds;
    double cpu_seconds = 0.0;
    double cpu_percent = 0.0;

    if (wall_delta < CPU_SAMPLE_SECONDS) {
        return shown_cpu_percent;
    }

    cpu_seconds = process_cpu_seconds();
    cpu_percent = (cpu_seconds - previous_cpu_seconds) / wall_delta * 100.0;

    previous_cpu_seconds = cpu_seconds;
    previous_wall_seconds = wall_seconds;
    shown_cpu_percent = (float)cpu_percent;

    return shown_cpu_percent;
}

void debug_draw(const Entity *player, unsigned long long tick){
    float velocity_x = 0.0f;
    float velocity_y = 0.0f;

    if (has_previous_player_position) {
        velocity_x = (player->x - previous_player_x) / GetFrameTime();
        velocity_y = (player->y - previous_player_y) / GetFrameTime();
    }

    previous_player_x = player->x;
    previous_player_y = player->y;
    has_previous_player_position = true;

    int next_y = OVERLAY_TOP_Y;

    draw_overlay_line(TextFormat("FPS: %d", GetFPS()), &next_y);
    draw_overlay_line(TextFormat("Frame: %.2f ms", GetFrameTime() * 1000.0f), &next_y);
    draw_overlay_line(TextFormat("CPU: %.1f %%", process_cpu_percent()), &next_y);
    draw_overlay_line(TextFormat("RAM: %.1f %%", process_ram_percent()), &next_y);
    draw_overlay_line(TextFormat("Pos: X: %.2f  Y: %.2f", player->x, player->y), &next_y);
    draw_overlay_line(TextFormat("Vel: %.1f  %.1f", velocity_x, velocity_y), &next_y);
    draw_overlay_line(TextFormat("Tick: %llu", tick), &next_y);
}
