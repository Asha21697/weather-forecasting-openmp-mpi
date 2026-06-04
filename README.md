# Weather Forecasting using OpenMP, MPI and Hybrid Parallel Computing

![Language](https://img.shields.io/badge/Language-C-blue)
![OpenMP](https://img.shields.io/badge/OpenMP-Parallel-orange)
![MPI](https://img.shields.io/badge/MPI-Distributed-green)
![Platform](https://img.shields.io/badge/Platform-Linux-yellow)
![HPC](https://img.shields.io/badge/HPC-Project-red)

A High Performance Computing (HPC) project that analyzes large-scale weather datasets using Serial Computing, OpenMP, MPI, and Hybrid MPI + OpenMP approaches. The project demonstrates how parallel computing techniques improve execution speed and scalability while processing weather data.

---

## Project Overview

A High Performance Computing (HPC) project that processes large-scale weather datasets using Serial, OpenMP, MPI, and Hybrid MPI + OpenMP implementations. The project evaluates performance, scalability, and speedup achieved through parallel computing techniques, reducing execution time from 230.22 seconds (Serial) to 8.51 seconds (Hybrid).

The implementation includes:

- Serial Computing
- OpenMP Parallel Programming
- MPI Distributed Computing
- Hybrid MPI + OpenMP Computing

The objective is to evaluate execution time, scalability, workload distribution, and computational efficiency using different HPC techniques.

---

## Architecture

```text
Weather Dataset
       |
       v
+------------------+
| Serial Version   |
+------------------+
       |
       v
+------------------+
| OpenMP Version   |
| Multi-threading  |
+------------------+
       |
       v
+------------------+
| MPI Version      |
| Multi-process    |
+------------------+
       |
       v
+------------------+
| Hybrid Version   |
| MPI + OpenMP     |
+------------------+
```

---

## Weather Parameters Analyzed

- Temperature
- Relative Humidity
- Dew Point
- Apparent Temperature
- Precipitation
- Rainfall
- Snowfall
- Wind Speed

---

## Technologies Used

- C Programming
- OpenMP
- MPI (OpenMPI / MPICH)
- Linux
- GCC Compiler
- High Performance Computing (HPC)

---

## Project Structure

```text
weather-forecasting-openmp-mpi/
│
├── serial/
│   └── weather_serial.c
│
├── openmp/
│   └── weather_openmp.c
│
├── mpi/
│   └── weather_mpi.c
│
├── hybrid/
│   └── weather_hybrid.c
│
├── screenshots/
│   ├── serial-output.jpg
│   ├── openmp-output.jpg
│   ├── mpi-output.jpg
│   ├── hybrid-output.jpg
│   ├── accuracy_comparison_graph.png
│   └── execution_speed_graph.png
│
├── docs/
│   ├── project-presentation.pptx
│   ├── project-report.pdf
│   └── compilation-commands.txt

├── README.md
├── LICENSE
└── .gitignore
```

---

## Features

- Weather data processing using C
- Parallel execution using OpenMP
- Distributed processing using MPI
- Hybrid MPI + OpenMP implementation
- Performance comparison between different computing models
- Scalability analysis
- Execution speed evaluation
- Large dataset processing

---

## Skills Demonstrated

- C Programming
- OpenMP Parallelization
- MPI Communication
- Hybrid Parallel Computing
- Linux Development
- Performance Benchmarking
- HPC Workloads
- Data Processing
- Parallel Algorithm Design

---

## Challenges Solved

- Large dataset processing
- Workload distribution across threads
- MPI reduction operations
- Hybrid MPI + OpenMP synchronization
- Performance optimization
- Efficient parallel execution

---

## Compilation

### Serial Version

```bash
gcc serial/weather_serial.c -o weather_serial -lm
```

### OpenMP Version

```bash
gcc -fopenmp openmp/weather_openmp.c -o weather_openmp -lm
```

### MPI Version

```bash
mpicc mpi/weather_mpi.c -o weather_mpi -lm
```

### Hybrid Version

```bash
mpicc -fopenmp hybrid/weather_hybrid.c -o weather_hybrid -lm
```

---

## Execution

### Serial

```bash
./weather_serial
```

### OpenMP

```bash
export OMP_NUM_THREADS=8
./weather_openmp
```

### MPI

```bash
mpirun -np 4 ./weather_mpi
```

### Hybrid MPI + OpenMP

```bash
export OMP_NUM_THREADS=4
mpirun -np 2 ./weather_hybrid
```

---

## Performance Results

| Implementation | Execution Time (Seconds) |
|---------------|--------------------------|
| Serial | 230.22 |
| OpenMP | 15.47 |
| MPI | 29.85 |
| Hybrid MPI + OpenMP | 8.51 |

### Performance Improvement

- OpenMP achieved approximately **14.88x speedup** over Serial execution.
- MPI achieved approximately **7.71x speedup** over Serial execution.
- Hybrid MPI + OpenMP achieved approximately **27.05x speedup** over Serial execution.

### Observations

- OpenMP significantly reduced execution time using multi-threading.
- MPI distributed the workload across multiple processes.
- Hybrid MPI + OpenMP achieved the best performance.
- The Hybrid implementation reduced execution time from 230.22 seconds to 8.51 seconds.
- Hybrid computing provided the highest speedup among all implementations.

---

## Execution Outputs

### Serial Output

![Serial Output](screenshots/serial-output.jpg)

### OpenMP Output

![OpenMP Output](screenshots/openmp-output.jpg)

### MPI Output

![MPI Output](screenshots/mpi-output.jpg)

### Hybrid Output

![Hybrid Output](screenshots/hybrid-output.jpg)

---

## Performance Graphs

### Accuracy Comparison

![Accuracy Comparison](screenshots/accuracy_comparison_graph.png)

### Execution Speed Comparison

![Execution Speed Comparison](screenshots/execution_speed_graph.png)

---

## HPC Concepts Demonstrated

- Parallel Computing
- Shared Memory Programming
- Distributed Memory Programming
- Hybrid Parallel Computing
- MPI Reduction Operations
- OpenMP Reduction
- Workload Distribution
- Scalability Analysis
- Performance Optimization
- Multi-threaded Processing

---

## Learning Outcomes

Through this project, I gained practical experience in:

- OpenMP Programming
- MPI Communication and Reduction
- Hybrid MPI + OpenMP Programming
- Linux-based Development
- Performance Benchmarking
- Large Dataset Processing
- HPC Application Development
- Parallel Computing Concepts

---

## Documentation

- Project Presentation: `docs/project-presentation.pptx`
- Project Report: `docs/project-report.pdf`
- Compilation Commands: `docs/compilation-commands.txt`

---

## Future Enhancements

- Real-Time Weather Data Processing
- Machine Learning Based Weather Prediction
- CUDA GPU Acceleration
- Cluster Deployment
- Advanced Statistical Analysis
- Cloud-Based HPC Deployment

---

## Author

**Asha Kamal**

GitHub: https://github.com/Asha21697

---

## License

This project is licensed under the MIT License.
