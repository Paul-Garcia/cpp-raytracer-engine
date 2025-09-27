# 🎨 C++ Raytracer Engine

A modern C++ raytracer implementation that renders 3D scenes with realistic lighting and shadows.

## ✨ Features

- **3D Primitives**: Spheres, planes, cones, cylinders, and torus shapes
- **Lighting System**: Ambient and directional lighting with shadow calculations
- **Configurable Scenes**: Easy scene setup via configuration files
- **PPM Output**: High-quality image rendering in PPM format
- **Modern C++**: Built with C++20 and mathematical vector operations

## 🚀 Quick Start

### Prerequisites
- C++20 compatible compiler (g++)
- libconfig++ library

### Installation
```bash
# Install dependencies (Ubuntu/Debian)
sudo apt-get install libconfig++-dev

# Clone and build
git clone <your-repo-url>
cd cpp-raytracer-engine
make
```

### Usage
```bash
# Run with default configuration
./raytracer config.cfg > output.ppm

# View the result (Linux)
eog output.ppm
```

## 📝 Configuration

Edit `config.cfg` to customize your scene:

```cfg
camera: {
    cam = (
        {x = 0; y = 0; z = 0; w = 800; h = 800; ...}
    );
};

primitives: {
    spheres = (
        {x = 0; y = 0; z = 12; rad = 2; color = {r = 255; g = 0; b = 0;};}
    );
};

lights: {
    directional = (
        {x = 5; y = 7; z = 10; i = 1; color = {r = 255; g = 255; b = 255;};}
    );
};
```

## 🏗️ Architecture

- **Object-Oriented Design**: Clean separation of shapes, lights, and camera
- **Factory Pattern**: Dynamic primitive creation from configuration
- **Mathematical Foundation**: 3D vector operations and ray-sphere intersections
- **Modular Structure**: Easy to extend with new primitives and effects

## 🎯 Supported Primitives

| Shape | Parameters | Description |
|-------|------------|-------------|
| Sphere | `x, y, z, rad` | Perfect spheres with customizable radius |
| Plane | `x, y, z, nx, ny, nz` | Infinite planes with normal vectors |
| Cone | `x, y, z, rad, h` | Conical shapes with base radius and height |
| Cylinder | `x, y, z, rad, h` | Cylindrical objects with radius and height |
| Torus | `x, y, z, maj, min` | Donut-shaped objects with major/minor radii |

## 📊 Performance

- **Resolution**: Configurable up to 4K rendering
- **Optimization**: Efficient ray-object intersection algorithms
- **Memory**: Minimal memory footprint with smart pointer usage

## 🛠️ Build Options

```bash
make          # Build the project
make clean    # Remove executable
make re       # Clean and rebuild
```

## 📄 License

This project is part of educational coursework and is available for learning purposes.

---

**Built with ❤️ using C++20**
