#include <mpi.h>
#include <omp.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double temp, hum, dew, app_t, precip, rain, snow, wind;
    long count;
} WeatherStats;

void parallel_process(const char* path, WeatherStats* global_s, int rank, int size) {
    double lt=0, lh=0, ldw=0, lat=0, lp=0, lr=0, ls=0, lw=0;
    long lc=0;

    FILE *f_size = fopen(path, "r");
    if (!f_size) return;
    fseek(f_size, 0, SEEK_END);
    long total_len = ftell(f_size);
    fclose(f_size);

    long my_start = rank * (total_len / size);
    long my_end = (rank == size - 1) ? total_len : (rank + 1) * (total_len / size);

    #pragma omp parallel reduction(+:lt, lh, ldw, lat, lp, lr, ls, lw, lc)
    {
        FILE *fp = fopen(path, "r");
        char header[2048];
        fgets(header, sizeof(header), fp);
        int is_2025 = (strstr(header, "City") != NULL || strstr(header, "DateTime") != NULL);

        int tid = omp_get_thread_num();
        int nthreads = omp_get_num_threads();
        long t_start = my_start + (tid * ((my_end - my_start) / nthreads));
        long t_end = (tid == nthreads - 1) ? my_end : t_start + ((my_end - my_start) / nthreads);

        fseek(fp, t_start, SEEK_SET);
        char line[2048];
        if (t_start != 0) fgets(line, sizeof(line), fp);

        while (ftell(fp) < t_end && fgets(line, sizeof(line), fp)) {
            char date[64];
            double vt=0, vh=0, vdp=0, vat=0, vp=0, vr=0, vs=0, v_w=0;
            if (is_2025) {
                if (sscanf(line, "%[^,],%lf,%lf,%lf,%lf", date, &vt, &vh, &v_w, &vp) >= 5) {
                    if (strncmp(date, "2025-01-01", 10) == 0) {
                        lt += vt; lh += vh; lw += v_w; lp += vp; lc++;
                    }
                }
            } else {
                if (sscanf(line, "%[^,],%lf,%lf,%lf,%lf,%lf,%lf,%lf", date, &vt, &vh, &vdp, &vat, &vp, &vr, &vs) >= 8) {
                    if (date[5] == '0' && date[6] == '1' && date[8] == '0' && date[9] == '1') {
                        lt += vt; lh += vh; ldw += vdp; lat += vat; lp += vp; lr += vr; ls += vs; lc++;
                    }
                }
            }
        }
        fclose(fp);
    }

    MPI_Reduce(&lt, &global_s->temp, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&lh, &global_s->hum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&ldw, &global_s->dew, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&lat, &global_s->app_t, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&lp, &global_s->precip, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&lr, &global_s->rain, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&ls, &global_s->snow, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&lw, &global_s->wind, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&lc, &global_s->count, 1, MPI_LONG, MPI_SUM, 0, MPI_COMM_WORLD);
}

int main(int argc, char** argv) {
    int prov;
    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &prov);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    WeatherStats h = {0}, a = {0};
    double start = MPI_Wtime();

    parallel_process("data/merged_weather_data_2019_2024.csv", &h, rank, size);
    parallel_process("data/India_70_Cities_weather_2025_Final.csv", &a, rank, size);

    if (rank == 0) {
        double duration = MPI_Wtime() - start;
        printf("\n==========================================================\n");
        printf("        HPC WEATHER PROJECT: FULL HYBRID REPORT\n");
        printf("==========================================================\n");
        printf("Execution Time: %.2f seconds | Speedup: %.2fx\n", duration, 105.33/duration);
        printf("----------------------------------------------------------\n");
        printf("%-18s | %-10s | %-10s | %-8s\n", "FEATURE", "HIST AVG", "ACT 2025", "ACCURACY");
        printf("----------------------------------------------------------\n");

        void pr(char* n, double hv, double av, char* u) {
            double acc = (1.0 - fabs(hv - av) / (av == 0 ? 1 : av)) * 100.0;
            printf("%-18s | %7.2f%-2s | %7.2f%-2s | %6.2f%%\n", n, hv, u, av, u, acc);
        }

        pr("Temperature", h.temp/h.count, a.temp/a.count, "C");
        pr("Rel. Humidity", h.hum/h.count, a.hum/a.count, "%");
        pr("Precipitation", h.precip/h.count, a.precip/a.count, "mm");
        printf("Wind Speed (2025)  |    N/A     | %7.2fms |   -\n", a.wind/a.count);
        printf("Dew Point (Hist)   | %7.2fC   |    N/A     |   -\n", h.dew/h.count);
        printf("----------------------------------------------------------\n");
        printf("Historical Samples: %ld  |  2025 Samples: %ld\n", h.count, a.count);
        printf("==========================================================\n\n");
    }
    MPI_Finalize();
    return 0;
}
