# Weather Forecasting using OpenMP, MPI and Hybrid Parallel Computing

![Language](https://img.shields.io/badge/Language-C-blue)
![OpenMP](https://img.shields.io/badge/OpenMP-Parallel-orange)
![MPI](https://img.shields.io/badge/MPI-Distributed-green)
![Platform](https://img.shields.io/badge/Platform-Linux-yellow)
![HPC](https://img.shields.io/badge/HPC-Project-red)

A High Performance Computing (HPC) project...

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
