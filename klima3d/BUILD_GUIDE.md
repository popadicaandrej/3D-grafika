# BUILD GUIDE - KLIMA3D Project

## Repository Structure

This repository contains two projects:

- **2Dgrafika/** - Original 2D air conditioner simulation (reference implementation)
- **klima3d/** - 3D OpenGL implementation that preserves all logic from the 2D project

The klima3d project is a complete 3D conversion of the 2D simulation, maintaining all original game logic while adding 3D rendering capabilities using OpenGL 3.3 Core Profile.

## Windows Build Instructions

### Prerequisites

- Windows 10/11
- Visual Studio 2019 or later with MSVC compiler
- CMake 3.10 or later
- vcpkg package manager

### Step 1: Install vcpkg

```powershell
cd C:\
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
```

### Step 2: Install Dependencies

```powershell
.\vcpkg install glfw3:x64-windows glm:x64-windows glad:x64-windows
```

### Step 3: Configure CMake

```powershell
cd C:\3Dgrafika\klima3d
mkdir build\windows-msvc-x64
cd build\windows-msvc-x64
cmake ..\.. -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake -A x64
```

Alternatively, if vcpkg is integrated with Visual Studio:

```powershell
cmake ..\.. -A x64
```

### Step 4: Build the Project

From the `build\windows-msvc-x64` directory:

```powershell
cmake --build . --config Release
```

Or open the generated solution in Visual Studio:

```powershell
cd C:\3Dgrafika\klima3d\build\windows-msvc-x64
start AC_Simulation_3D.sln
```

Then build from Visual Studio (Build → Build Solution or press F7).

### Step 5: Run the Application

The executable is located at:

```
build\windows-msvc-x64\bin\Release\AC_Simulation_3D.exe
```

Or run from the build directory:

```powershell
cd C:\3Dgrafika\klima3d\build\windows-msvc-x64
.\bin\Release\AC_Simulation_3D.exe
```

## Asset Loading System

The project uses a stable asset loading system that works regardless of the current working directory.

### Asset Directory Structure

During the build process, CMake automatically copies the `assets` directory from the source tree to the executable output directory:

```
klima3d/
├── assets/
│   ├── shader.vert
│   └── shader.frag
└── build/windows-msvc-x64/bin/Release/
    ├── AC_Simulation_3D.exe
    └── assets/
        ├── shader.vert
        └── shader.frag
```

### How Assets Are Loaded

1. **Build-time**: The CMake post-build step (defined in `CMakeLists.txt`) copies `klima3d/assets/` to `<exe_dir>/assets/` after each build.

2. **Runtime**: The application uses `PathUtils.h` to:
   - Get the executable directory using Win32 API (`GetModuleFileNameW`)
   - Construct the absolute path to `<exe_dir>/assets/`
   - Load shader files from this absolute path

This ensures shaders are found correctly whether running from:
- Visual Studio (F5)
- PowerShell from any directory
- Command prompt
- Double-clicking the executable

## System Mapping: 2D → 3D

### Reused Systems (Logic Preserved from 2D Project)

These systems maintain the exact same logic and formulas from the 2D implementation:

#### 1. Temperature Convergence Logic
- **Location**: `ACUnit.h::update()`
- **Logic**: Temperature gradually converges to target using the same convergence rate formula
- **State**: `measuredTemp`, `targetTemp`, `convergenceRate`

#### 2. Flap Animation System
- **Location**: `ACUnit.h::update()`
- **Logic**: Progress variable (0.0 → 1.0) increases at the same animation speed
- **State**: `flapProgress`, `flapAnimSpeed`
- **3D Adaptation**: Progress converted to rotation angle (0° → 45°)

#### 3. Bowl Filling Mechanics
- **Location**: `Bowl.h::addWater()`
- **Logic**: Identical fill increment and capacity checking
- **State**: `fillAmount`, `maxCapacity`, `isFull`
- **3D Adaptation**: Water level rendered as 3D cylinder with visual fill indicator

#### 4. State Machine
- **Location**: `ACUnit.h`, `Bowl.h`
- **Logic**: Same state transitions (AC on/off, cooling/heating modes, bowl pickup/putdown/empty)
- **States**: `isOn`, `mode`, `inHand`, `isFull`
- **3D Adaptation**: States control 3D rendering (LED lighting, fan rotation, particle spawning)

#### 5. Droplet Physics
- **Location**: `Droplet.h::update()`
- **Logic**: Same gravity constant (-9.8), velocity integration, collision detection
- **State**: `position`, `velocity`, `active`
- **3D Adaptation**: Droplets rendered as 3D spheres with transparency

#### 6. Particle System
- **Location**: `ACUnit.h::update()`, `ACUnit.h::renderParticles()`
- **Logic**: Same spawn timer, decay rate, lifetime management
- **State**: `particleSpawnTimer`, `particleSpawnRate`, `particle.life`
- **3D Adaptation**: Particles rendered as 3D spheres with alpha blending

#### 7. Frame Limiter
- **Location**: `main.cpp` main loop
- **Logic**: Same 75 FPS target, frame time calculation
- **3D Adaptation**: Uses `std::chrono::steady_clock` with sleep for precise timing

#### 8. Automatic Shutoff
- **Location**: `main.cpp` update loop
- **Logic**: AC turns off when bowl is full
- **3D Adaptation**: Same condition check, triggers 3D state changes

### Adapted Systems (3D Rendering Components)

These are new 3D-specific systems that replace 2D rendering:

#### 1. Camera System
- **New**: `Camera.h` - FPS-style camera with mouse look
- **Purpose**: Provides view and projection matrices for 3D rendering
- **Features**: Yaw/pitch rotation, ray casting for object picking

#### 2. Shader Pipeline
- **New**: `Shader.h`, `shader.vert`, `shader.frag`
- **Purpose**: OpenGL shader program management
- **Features**: Blinn-Phong lighting, transparency, texture support

#### 3. Mesh System
- **New**: `Mesh.h` - VAO/VBO wrapper with primitive generators
- **Purpose**: 3D geometry generation and rendering
- **Features**: Cube, sphere, cylinder generators with proper normals

#### 4. 3D Rendering Pipeline
- **New**: Transform matrices, depth testing, face culling
- **Purpose**: Convert 2D drawing calls to 3D mesh rendering
- **Features**: Model/view/projection matrices, lighting calculations

#### 5. Ray Picking System
- **New**: Camera ray generation for 3D object selection
- **Purpose**: Replace 2D point-in-rectangle checks with 3D ray-sphere/ray-box intersections
- **Features**: Screen-to-world ray casting for LED and bowl clicking

#### 6. Lighting System
- **New**: Main directional light + LED point light
- **Purpose**: 3D illumination for realistic rendering
- **Features**: Ambient, diffuse, specular components with attenuation

## Build Configuration

### CMake Settings

The project uses:
- **C++ Standard**: C++17
- **OpenGL Version**: 3.3 Core Profile
- **Output Directory**: `build/windows-msvc-x64/bin/`
- **Asset Copy**: Automatic via post-build command

### vcpkg Integration

The project automatically detects and uses vcpkg-installed packages:
- `glfw3` - Window and input management
- `glm` - Mathematics library
- `glad` - OpenGL function loader

If vcpkg packages are not found, the build system falls back to local `glad.c` if present.

## Running the Application

### Controls

- **Mouse**: Look around (FPS camera)
- **UP Arrow**: Increase target temperature
- **DOWN Arrow**: Decrease target temperature
- **Left Click**: Toggle AC (click LED) or pick up bowl
- **SPACE**: Empty bowl (when facing away from AC) or return bowl (when facing AC)
- **D**: Toggle depth test
- **C**: Toggle face culling
- **ESC**: Exit application

### Expected Behavior

- Application starts in fullscreen mode on primary monitor
- All 2D logic systems work identically (temperature, fan, flap, particles, droplets)
- Frame rate is capped at exactly 75 FPS
- Assets load from `<exe_dir>/assets/` regardless of working directory

## Troubleshooting

### Assets Not Found

If shaders fail to load:
1. Verify `assets/` directory exists in source tree (`klima3d/assets/`)
2. Rebuild the project to trigger asset copy
3. Check that `build/windows-msvc-x64/bin/Release/assets/` contains shader files

### Build Errors

If CMake cannot find packages:
1. Verify vcpkg toolchain file path is correct
2. Ensure packages are installed: `vcpkg list`
3. Reinstall packages if needed: `vcpkg install glfw3:x64-windows glm:x64-windows glad:x64-windows`

### Runtime Errors

If the application crashes:
1. Check console output for OpenGL errors
2. Verify graphics drivers support OpenGL 3.3
3. Ensure all DLLs are present (glfw3.dll should be next to executable)
