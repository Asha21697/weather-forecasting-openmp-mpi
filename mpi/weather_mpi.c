#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    double temp, hum, dew, app_t, precip, rain, snow, wind;
    long count;
} WeatherStats;

void process_mpi(const char* path, WeatherStats* g, int rank, int size)
{
    FILE *f = fopen(path,"r");
    if(!f) return;

    fseek(f,0,SEEK_END);
    long fs = ftell(f);
    fclose(f);

    long start = rank*(fs/size);
    long end   = (rank==size-1)? fs : (rank+1)*(fs/size);

    WeatherStats l={0};

    FILE *fp = fopen(path,"r");
    char header[2048];
    fgets(header,sizeof(header),fp);
    int is_2025 = strstr(header,"DateTime")!=NULL;

    fseek(fp,start,SEEK_SET);
    if(start!=0){
        char dump[2048];
        fgets(dump,sizeof(dump),fp);
    }

    char line[2048];
    while(ftell(fp)<end && fgets(line,sizeof(line),fp)){
        char d[64];
        double vt=0,vh=0,vdp=0,vat=0,vp=0,vr=0,vs=0,vw=0;

        if(is_2025){
            if(sscanf(line,"%[^,],%lf,%lf,%lf,%lf",d,&vt,&vh,&vw,&vp)>=2){
                l.temp+=vt; l.hum+=vh; l.wind+=vw; l.precip+=vp; l.count++;
            }
        } else {
            if(sscanf(line,"%[^,],%lf,%lf,%lf,%lf,%lf,%lf,%lf",
                      d,&vt,&vh,&vdp,&vat,&vp,&vr,&vs)>=2){
                l.temp+=vt; l.hum+=vh; l.dew+=vdp; l.app_t+=vat;
                l.precip+=vp; l.rain+=vr; l.snow+=vs; l.count++;
            }
        }
    }
    fclose(fp);

    MPI_Reduce(&l.temp,&g->temp,1,MPI_DOUBLE,MPI_SUM,0,MPI_COMM_WORLD);
    MPI_Reduce(&l.hum,&g->hum,1,MPI_DOUBLE,MPI_SUM,0,MPI_COMM_WORLD);
    MPI_Reduce(&l.dew,&g->dew,1,MPI_DOUBLE,MPI_SUM,0,MPI_COMM_WORLD);
    MPI_Reduce(&l.app_t,&g->app_t,1,MPI_DOUBLE,MPI_SUM,0,MPI_COMM_WORLD);
    MPI_Reduce(&l.precip,&g->precip,1,MPI_DOUBLE,MPI_SUM,0,MPI_COMM_WORLD);
    MPI_Reduce(&l.rain,&g->rain,1,MPI_DOUBLE,MPI_SUM,0,MPI_COMM_WORLD);
    MPI_Reduce(&l.snow,&g->snow,1,MPI_DOUBLE,MPI_SUM,0,MPI_COMM_WORLD);
    MPI_Reduce(&l.wind,&g->wind,1,MPI_DOUBLE,MPI_SUM,0,MPI_COMM_WORLD);
    MPI_Reduce(&l.count,&g->count,1,MPI_LONG,MPI_SUM,0,MPI_COMM_WORLD);
}

int main(int argc,char** argv)
{
    MPI_Init(&argc,&argv);
    int rank,size;
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);

    WeatherStats h={0},a={0};
    double t0=MPI_Wtime();

    process_mpi("data/merged_weather_data_2019_2024.csv",&h,rank,size);
    process_mpi("data/India_70_Cities_weather_2025_Final.csv",&a,rank,size);

    if(rank==0){
        double t=MPI_Wtime()-t0;
        printf("\n==========================================================\n");
        printf("        HPC WEATHER PROJECT: FULL MPI REPORT\n");
        printf("==========================================================\n");
        printf("Execution Time: %.2f seconds\n",t);
        printf("Temperature | %6.2f | %6.2f\n",h.temp/h.count,a.temp/a.count);
        printf("Humidity    | %6.2f | %6.2f\n",h.hum/h.count,a.hum/a.count);
        printf("Precip      | %6.2f | %6.2f\n",h.precip/h.count,a.precip/a.count);
        printf("Wind (2025) |  N/A  | %6.2f\n",a.wind/a.count);
        printf("==========================================================\n");
    }

    MPI_Finalize();
    return 0;
}
