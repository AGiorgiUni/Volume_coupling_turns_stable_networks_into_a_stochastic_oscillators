# Volume coupling turns stable networks into stochastic oscillators

Code for the paper **"Volume coupling turns stable networks into stochastic oscillators"**, written by Alessandro Giorgi, Malthe S. Nordentoft and Mathias S. Heltberg.

## Repository contents

| File type | Purpose |
|-----------|---------|
| `*.cpp`   | Gillespie (stochastic simulation algorithm) simulations that generate the data used in the paper. |
| `*.ipynb` | Jupyter notebooks that reproduce the figures. They require the data produced by the Gillespie simulations. |

## Workflow

1. **Generate the data.** Compile and run the C++ programs to produce the simulation output.
2. **Make the figures.** Open the notebooks and run them on the generated data.

The notebooks do not generate any data themselves: the simulations must be run first.

## Running the simulations

Compile each `.cpp` file with a standard C++ compiler, for example:

```bash
g++ -O3 -std=c++17 <simulation>.cpp -o <simulation>
./<simulation>
```

Replace `<simulation>` with the name of the file you want to run. Otherwise, replace the name of the file in the Makefile.

### Controlling the level of stochasticity

The level of stochasticity is set by the **total volume** of the system. Change the total volume parameters in the `.cpp` files before compiling:

- smaller volume: stronger stochastic fluctuations;
- larger volume: weaker noise, closer to the deterministic limit.

## Reproducing the figures

1. Make sure the Gillespie data have been generated and are in the location the notebooks expect.
2. Start Jupyter and open the notebook of interest:

   ```bash
   jupyter notebook
   ```

3. Run all cells to reproduce the corresponding figure.

Typical Python dependencies are `numpy`, `scipy`, `matplotlib` and `jupyter`.

## Citation

If you use this code, please cite:

> A. Giorgi, M. S. Nordentoft, M. S. Heltberg, *Volume coupling turns stable networks into stochastic oscillators*.

## Authors

- Alessandro Giorgi
- Malthe S. Nordentoft
- Mathias S. Heltberg
