# Line Drawing Algorithms

This project implements two classic line drawing algorithms in C using the SDL2 library for visualization.

## Algorithms Implemented

*   **DDA (Digital Differential Analyzer)**: The DDA algorithm is a simple and efficient method for drawing lines on a grid. It works by calculating the slope of the line and then incrementally moving along the x and y axes.

*   **Bresenham's Line Algorithm**: Bresenham's algorithm is another efficient line drawing algorithm that uses only integer arithmetic. It is more accurate and efficient than the DDA algorithm.

## Dependencies

To compile and run this project, you will need the SDL2 library installed on your system.

### Installation on Debian/Ubuntu

```bash
sudo apt-get update
sudo apt-get install libsdl2-dev
```

## Compilation

To compile the source files, you can use `gcc`.

### DDA Algorithm

```bash
gcc DDAline.c -o DDA -lSDL2
```

### Bresenham's Algorithm

```bash
gcc BresenhamLine.c -o Bresenham -lSDL2
```

## Usage

After compiling, you can run the executables to see the algorithms in action.

### DDA

```bash
./DDA
```

### Bresenham

```bash
./Bresenham
```

This will open a window and draw a line using the respective algorithm.
