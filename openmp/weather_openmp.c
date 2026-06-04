#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <omp.h>

typedef struct {
    double temp, hum, dew, app_t, precip, rain, snow, wind;
    long count;
} WeatherStats;

void process_openmp(const char* path, WeatherStats* s)
{
    FILE *f = fopen(path,"r");
    if(!f) return;

    fseek(f,0,SEEK_END);
    long file_size = ftell(f);
    fclose(f);

    #pragma omp parallel
    {
        WeatherStats local = {0};

        FILE *fp = fopen(path,"r");
        char header[2048];
        fgets(header,sizeof(header),fp);

        int is_2025 = strstr(header,"DateTime")!=NULL;

        int tid = omp_get_thread_num();
        int nt  = omp_get_num_threads();

        long start = tid * (file_size / nt);
        long end   = (tid==nt-1)? file_size : (tid+1)*(file_size/nt);

        fseek(fp,start,SEEK_SET);
        if(start!=0){
            char dump[2048];
            fgets(dump,sizeof(dump),fp);
        }

        char line[2048];
        while(ftell(fp)<end && fgets(line,sizeof(line),fp))
        {
            char d[64];
            double vt=0,vh=0,vdp=0,vat=0,vp=0,vr=0,vs=0,vw=0;

            if(is_2025){
                if(sscanf(line,"%[^,],%lf,%lf,%lf,%lf",d,&vt,&vh,&vw,&vp)>=2){
                    local.temp+=vt;
                    local.hum+=vh;
                    local.wind+=vw;
                    local.precip+=vp;
                    local.count++;
                }
            } else {
                if(sscanf(line,"%[^,],%lf,%lf,%lf,%lf,%lf,%lf,%lf",
                          d,&vt,&vh,&vdp,&vat,&vp,&vr,&vs)>=2){
                    local.temp+=vt;
                    local.hum+=vh;
                    local.dew+=vdp;
                    local.app_t+=vat;
                    local.precip+=vp;
                    local.rain+=vr;
                    local.snow+=vs;
                    local.count++;
                }
            }
        }
        fclose(fp);

        #pragma omp critical
        {
            s->temp+=local.temp;
            s->hum+=local.hum;
            s->dew+=local.dew;
            s->app_t+=local.app_t;
            s->precip+=local.precip;
            s->rain+=local.rain;
            s->snow+=local.snow;
            s->wind+=local.wind;
            s->count+=local.count;
        }
    }
}

int main()
{
    WeatherStats h={0}, a={0};
    double t0 = omp_get_wtime();

    process_openmp("data/merged_weather_data_2019_2024.csv",&h);
    process_openmp("data/India_70_Cities_weather_2025_Final.csv",&a);

    double t = omp_get_wtime()-t0;

    printf("\n==========================================================\n");
    printf("        HPC WEATHER PROJECT: FULL OPENMP REPORT\n");
    printf("==========================================================\n");
    printf("Execution Time: %.2f seconds\n",t);
    printf("----------------------------------------------------------\n");
    printf("Temperature     | %6.2f C | %6.2f C\n",h.temp/h.count,a.temp/a.count);
    printf("Humidity        | %6.2f %%| %6.2f %%\n",h.hum/h.count,a.hum/a.count);
    printf("Precipitation   | %6.2f mm| %6.2f mm\n",h.precip/h.count,a.precip/a.count);
    printf("Wind Speed      |   N/A   | %6.2f ms\n",a.wind/a.count);
    printf("----------------------------------------------------------\n");
    printf("Hist Samples: %ld | 2025 Samples: %ld\n",h.count,a.count);
    printf("==========================================================\n");
}
