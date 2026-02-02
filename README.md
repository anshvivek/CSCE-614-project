# CSCE614 - Term Project done by Group 23
Modern Cache Replacement Policies for Multi-Core Systems: A Comparative Study of PACIPV, Drishti, and Classical Approaches

### Project Description:
##### Project Goal: 
The goal of this project is to study and evaluate modern last-level cache (LLC) replacement policies for multi-core processors, with a focus on understanding how lightweight, specialization-aware mechanisms can improve cache efficiency over classical approaches.  

Specifically, we implement and analyze **PACIPV** (Prefetch-Aware Cache Insertion and Promotion Vectors) and **Dynamic Sampled Cache (DSC)** from **Drishti** within the ZSim microarchitectural simulator. These techniques are compared against traditional policies such as **LRU** and **SRRIP** using SPEC CPU2006 and PARSEC workloads on an 8-core system.  

The project aims to:
- Quantify performance differences in terms of IPC and MPKI.
- Understand how prefetch-awareness and miss-pressure–aware sampling affect replacement decisions.
- Identify workload characteristics where modern policies outperform classical designs.
- Evaluate the practicality of these policies in realistic, sliced LLC environments.

### Paper Sources
This project is primarily based on the following research works:

- **PACIPV**:  
  *Mostofi et al., “Light-weight cache replacement for instruction heavy workloads,”*  
  Proceedings of the 52nd Annual International Symposium on Computer Architecture (ISCA), 2025.

- **Drishti (Dynamic Sampled Cache)**:  
  *Sweta et al., “Drishti: Do not forget slicing while designing last-level cache replacement policies for many-core systems,”*  
  Proceedings of the 58th IEEE/ACM International Symposium on Microarchitecture (MICRO), 2025.

Additional background and baselines draw from classic and modern cache replacement literature, including **LRU**, **SRRIP**.

### 1. To replicate our results, perform the following commands - 

##### 1. Clone this repository
```
https://github.com/CSCE-614-EJKIM-F25/Term-Project-23---Repository
```
##### 2. Unzip benchmarks files
```
zip -F benchmarks.zip --out single-benchmark.zip && unzip single-benchmark.zip && mkdir benchmarks/parsec-2.1/inputs/streamcluster
```

### 2. Environemnt setup

To set up the Python environment for the first time, run the following commands.

```
$ python -m venv venv
$ source venv/bin/activate
$ pip install scons
```

Everytime you want to build or run zsim, you need to setup the environment variables first.

```
$ source venv/bin/activate
$ source setup_env
```

##### 3. Compile zsim

```
$ cd zsim
$ scons -j4
```

You need to compile the code each time you make a change.

### 3. Our implementations:

We have implemented 3 methods - **SRRIPDrishti, PACIPV, PACIPVDrishti** which are based on the papers [Drishti: Do Not Forget Slicing While Designing Last-Level Cache Replacement Policies for Many-Core Systems](https://www.cse.iitb.ac.in/~biswa/MICRO25.pdf) and [Light-weight Cache Replacement for Instruction Heavy Workloads](https://dl.acm.org/doi/pdf/10.1145/3695053.3730993). Ensure you have already complied zsim following the above instructions before proceeding further.

#####  Choose any method you wish to replicate (say PACIPV) on a particular benchmark (say x264 which is a PARSEC benchmark)
Run these commands on the terminal while in the zsim directory - 
```
./hw4runscript PARSEC x264 PACIPV
```

For other methods, change PACIPV to the name of the method you wish to replicate from above. 
For other benchmarks, change x264 to the name of the benchmark you wish to run it on. Also take care of whether it is a SPEC or PARSEC based benchmark and change the command accordingly.


### Repo Structure:
The structure of the `zsim` directory (where all changes were made) is as follows:
```text
/zsim
├── LICENSE
├── README.md
├── README.stats
├── SConstruct
├── SPECtestformatmodifier_z.txt
├── benchADM.par
├── configs
│   └── hw4
│       ├── LRU
│       ├── PACIPV
│       ├── PACIPVDrishti
│       ├── SRRIP
│       └── SRRIPDrishti
├── output
│   └── hw4
│       ├── LRU
│       ├── PACIPV
│       ├── PACIPVDrishti
│       ├── SRRIP
│       └── SRRIPDrishti
├── hw2runscript
├── hw4runscript
├── misc/
├── spooles.out
├── src/   # contains all source codes
└── tests/
```

The output directory for each benchmark will look like (for eg: x264)- 

```text
x264
├── heartbeat
├── out.cfg
├── x264.log
├── zsim.h5
├── zsim.out
├── zsim-cmp.h5
└── zsim-ev.h5
```

`Term-Project-23---Repository` structure (showing `plots_and_data`):

```text
├── plots_and_data/
│   ├── csce-614-data.xlsx
│   ├── plots_PARSEC.ipynb
│   ├── plots_SPECfloat.ipynb
│   └── plots_SPECint.ipynb
├── tools/
├── venv/
├── zsim/
├── benchmarks.zip
├── benchmarks.z01
├── benchmarks.z02
├── benchmarks.z03
├── setup_env
└── README.md
```
### Plotting graphs 


#### 1) Data setup
For each PARSEC benchmark, the notebook stores the measured results for each cache replacement policy (LRU, SRRIP, SRRIP+Drishti, PACIPV, PACIPV+Drishti) in Python dictionaries.  
Each dictionary contains the same benchmark list and the metric arrays (e.g., `total_cycle`, `IPC`, `MPKI`, etc.).

#### 2) Select the metric to plot
To generate a graph, the notebook selects:
- the shared `benchmark` list (x-axis labels), and
- one metric array per policy (e.g., `total_cycle` for the “Total Cycles” figure).

#### 3) Create a grouped bar chart
A grouped bar chart is produced by:
- creating evenly spaced x positions for each benchmark,
- choosing a fixed bar width, and
- plotting one bar per policy at an offset around each benchmark position (so the five policies appear side-by-side for each benchmark).

#### 4) Formatting for readability
The plot is then formatted with:
- axis labels and a title,
- rotated benchmark names on the x-axis,
- a legend to identify policies,
- a light y-grid to compare values,
- plain (non-scientific) y-axis formatting, and
- layout tightening so labels do not overlap.

*(The same workflow is reused for other figures—only the selected metric changes, e.g., plotting `IPC` or `MPKI` instead of `total_cycle`.)*


To run the notebook locally:
1. Install Python 3.10+ from https://www.python.org/downloads/
2. In a terminal:
   ```bash
   python -m pip install --upgrade pip
   pip install notebook numpy pandas matplotlib
   jupyter notebook
   ```
3. Open `plots_PARSEC.ipynb` in the browser and run cells.

### Key changes in the files in src:

| File | Purpose |
|------|---------|
| pacipv_repl.h | PACIPV replacement policy implementation |
| init.cpp | Instantiation of PACIPV and DSC; config extension |
| dynamic_sampled_cache.h | DSC logic and sampling mechanism |
| cache_arrays.h/.cpp | DSC integration into cache lookup path |


**SUMMARY OF ZSIM MODIFICATIONS FOR PACIPV AND Drishti's Dynamic Sampled Cache(DSC).**

Together, these additions enable a controlled comparison of classical and modern replacement schemes under meaningful, real-world workloads.

Other minor changes like `configs`, `hw4runscript` were made to adapt the code and commands to our new methods.









