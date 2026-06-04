#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct {
    double temp, hum, dew, app_t, precip, rain, snow, wind;
    long count;
} WeatherStats;

void process_file(const char* path, WeatherStats* s) {
    FILE *fp = fopen(path, "r");
    if (!fp) { printf("Error: Could not open %s\n", path); return; }

    char line[2048];
    fgets(line, sizeof(line), fp); // Skip Header

    int is_2025 = (strstr(line, "City") != NULL || strstr(line, "DateTime") != NULL);

    while (fgets(line, sizeof(line), fp)) {
        char date[64];
        double vt=0, vh=0, vdp=0, vat=0, vp=0, vr=0, vs=0, vw=0;

        if (is_2025) {
            // 2025 Format: DateTime, temp, hum, wind, precip, City, Lat, Long
            if (sscanf(line, "%[^,],%lf,%lf,%lf,%lf", date, &vt, &vh, &vw, &vp) >= 5) {
                if (strncmp(date, "2025-01-01", 10) == 0) {
                    s->temp += vt; s->hum += vh; s->wind += vw; s->precip += vp;
                    s->count++;
                }
            }
        } else {
            // Historical Format: date, temp, hum, dew, app_t, precip, rain, snow
            if (sscanf(line, "%[^,],%lf,%lf,%lf,%lf,%lf,%lf,%lf",
                       date, &vt, &vh, &vdp, &vat, &vp, &vr, &vs) >= 8) {
                if (date[5] == '0' && date[6] == '1' && date[8] == '0' && date[9] == '1') {
                    s->temp += vt; s->hum += vh; s->dew += vdp; s->app_t += vat;
                    s->precip += vp; s->rain += vr; s->snow += vs;
                    s->count++;
                }
            }
        }
    }
    fclose(fp);
}

int main() {
    WeatherStats hist = {0}, act = {0};
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    process_file("data/merged_weather_data_2019_2024.csv", &hist);
    process_file("data/India_70_Cities_weather_2025_Final.csv", &act);

    clock_gettime(CLOCK_MONOTONIC, &end);
    double time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("\n==========================================================\n");
    printf("        HPC WEATHER PROJECT: FULL FEATURE REPORT\n");
    printf("==========================================================\n");
    printf("Execution Time: %.2f seconds\n", time);
    printf("----------------------------------------------------------\n");
    printf("%-20s | %-12s | %-10s | %-8s\n", "FEATURE", "HIST (19-24)", "ACT (2025)", "ACCURACY");
    printf("----------------------------------------------------------\n");

    auto void print_row(char* name, double h_val, double a_val, char* unit);
    void print_row(char* name, double h_val, double a_val, char* unit) {
        if (a_val == 0 && h_val == 0) {
            printf("%-20s | %10s   | %10s   | %8s\n", name, "N/A", "N/A", "-");
        } else {
            double acc = (1.0 - fabs(h_val - a_val) / (a_val == 0 ? 1 : a_val)) * 100.0;
            printf("%-20s | %8.2f %-2s | %6.2f %-2s | %6.2f%%\n", name, h_val, unit, a_val, unit, acc);
        }
    }

    print_row("Temperature", hist.temp/hist.count, act.temp/act.count, "C");
    print_row("Rel. Humidity", hist.hum/hist.count, act.hum/act.count, "%");
    print_row("Precipitation", hist.precip/hist.count, act.precip/act.count, "mm");
    print_row("Wind Speed", 0, act.wind/act.count, "ms"); // Only in 2025
    print_row("Dew Point", hist.dew/hist.count, 0, "C");   // Only in Hist
    print_row("Apparent Temp", hist.app_t/hist.count, 0, "C"); // Only in Hist
    print_row("Rain", hist.rain/hist.count, 0, "mm");    // Only in Hist
    print_row("Snowfall", hist.snow/hist.count, 0, "cm"); // Only in Hist

    printf("----------------------------------------------------------\n");
    printf("Total Historical Samples: %ld\n", hist.count);
    printf("Total 2025 Samples:       %ld\n", act.count);
    printf("==========================================================\n\n");

    return 0;
}
