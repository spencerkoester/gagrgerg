# 🏔️ Procedural Mountain System for UE5.7.4

A complete C++ procedural mountain generation system for Unreal Engine 5.7.4 designed for large open-world games like Assassin's Creed.

## ✨ Features

✅ **Perlin Noise Terrain** - Realistic procedural mountain generation  
✅ **3 Auto-Generated Climb Routes** - Parkour paths for vertical traversal  
✅ **Live Editor Preview** - Real-time parameter adjustment  
✅ **Optimized Performance** - Async physics cooking for large worlds  
✅ **Fully Configurable** - Height, scale, roughness, resolution  
✅ **Collision Ready** - Built-in physics mesh generation  
✅ **Height-Based Coloring** - Green valleys → brown dirt → gray rock → white peaks  

## 🚀 Quick Start

### Step 1: Download
- Click **Code** → **Download ZIP**
- Extract to: `C:\Users\YourName\Documents\Unreal Projects\ProceduralMountain\`

### Step 2: Build
- Right-click `ProceduralMountain.uproject` → **Generate Visual Studio project files**
- Open `ProceduralMountain.sln` in Visual Studio
- **Build** → **Build Solution** (Ctrl+Shift+B)

### Step 3: Launch
- Double-click `ProceduralMountain.uproject`
- Wait for compilation
- When editor opens, drag `AProceduralMountainActor` into your level

### Step 4: Customize
In the **Details** panel, adjust:
- **Mountain Height** - Peak elevation (500-3000)
- **Noise Scale** - Terrain detail (0.001-0.01)
- **Roughness** - Terrain variation (0-1)
- **Grid Resolution** - Vertex density (50-200)
- **Num Climb Routes** - Parkour paths (1-5)

**Mountain updates in real-time!** 🎉

## 📁 Project Structure

```
ProceduralMountain/
├── Source/
│   ├── ProceduralMountain/
│   │   ├── Public/
│   │   │   └── ProceduralMountainActor.h
│   │   ├── Private/
│   │   │   └── ProceduralMountainActor.cpp
│   │   └── ProceduralMountain.Build.cs
│   └── ProceduralMountain.Target.cs
├── ProceduralMountain.uproject
└── README.md
```

## 🎮 Usage

### In Blueprint/C++:

```cpp
AProceduralMountainActor* Mountain = GetWorld()->SpawnActor<AProceduralMountainActor>();
Mountain->MountainHeight = 1500.0f;
Mountain->NoiseScale = 0.004f;
Mountain->Roughness = 0.7f;
Mountain->RegenerateMountain();
```

### Editor Parameters:

| Parameter | Range | Effect |
|-----------|-------|--------|
| **Mountain Height** | 500-3000 | Peak elevation |
| **Noise Scale** | 0.001-0.01 | Terrain detail frequency |
| **Roughness** | 0-1 | Terrain roughness intensity |
| **Random Seed** | Any int | Unique terrain variation |
| **Grid Resolution** | 50-200 | Mesh vertex density |
| **Grid Size** | 1000-10000 | Mountain base diameter |
| **Num Climb Routes** | 1-5 | Number of parkour paths |
| **Climb Route Width** | 100-500 | Width of traversable paths |

## 🧗 Climb Routes System

The mountain automatically generates **2-3 parkour paths** spaced evenly around the peak:

- **Route Distribution** - Evenly spaced (0°, 120°, 240°)
- **Smooth Elevation** - Routes blend naturally with terrain
- **Climbable Paths** - Wide, climbable surfaces
- **Challenging Design** - Suitable for Assassin's Creed-style parkour

## 🔧 Technical Details

### Noise Generation
- **Perlin Noise** - 2D noise with gradient interpolation
- **Seamless Tiling** - Seed-based randomization
- **Smooth Interpolation** - Smoothstep curves for natural transitions

### Performance
- **Async Physics Cooking** - Non-blocking collision generation
- **Optimized Mesh** - Efficient triangle generation
- **Normal Calculation** - Per-vertex smooth normals
- **Height-Based Colors** - Altitude-dependent vertex coloring

### Collision
- **Complex Collision** - Accurate terrain collision
- **Physics-Enabled** - Full physics simulation support
- **Async Generation** - Non-blocking collision cooking

## 🛠️ Customization

### Extend for Castles/Buildings:

```cpp
// Place actor on mountain terrain
void PlaceActorOnMountain(FVector Location)
{
    float TerrainHeight = CalculateHeightAtPosition(Location.X, Location.Y);
    Location.Z = TerrainHeight;
    
    AYourActor* Actor = GetWorld()->SpawnActor<AYourActor>(Location);
}
```

### Advanced Terrain Modification:

1. **Add Erosion** - Modify `CalculateHeightAtPosition()` 
2. **Layered Noise** - Implement fBm (Fractional Brownian Motion)
3. **Ridge Features** - Add ridge noise for cliffs
4. **Volcanic Features** - Create caldera formations

## ⚙️ Requirements

- **Unreal Engine 5.7.4**
- **Visual Studio 2022** (or later)
- **ProceduralMeshComponent** plugin (included)

## 🎯 Performance Tips

- Start with **Grid Resolution = 75**
- Adjust **Noise Scale** for detail vs. performance
- Use **Async Physics Cooking** (enabled by default)
- Combine with Nanite for large-scale LOD

## 🐛 Troubleshooting

**Mountain doesn't appear:**
- ✓ Check `MountainMesh` visibility
- ✓ Verify `GridResolution > 0`
- ✓ Ensure `GridSize > 0`

**Collision not working:**
- ✓ Enable `bGenerateCollision = true`
- ✓ Check project Physics settings
- ✓ Verify actor collision presets

**Compile errors:**
- ✓ Regenerate Visual Studio files
- ✓ Clean solution and rebuild
- ✓ Verify ProceduralMeshComponent is enabled

## 📝 Code Structure

### AProceduralMountainActor (Main Class)

**Components:**
- `UProceduralMeshComponent` - Mesh rendering
- Perlin Noise Generator - Terrain generation
- Climb Route System - Parkour paths
- Physics Collision - Async cooking

**Key Methods:**
- `GenerateMountain()` - Create mountain mesh
- `CalculateHeightAtPosition()` - Get terrain height
- `GenerateClimbRoutes()` - Create parkour paths
- `GetPerlinNoise()` - 2D Perlin noise

## 🎓 Learning Resources

- **Perlin Noise**: Improved Perlin Noise (Ken Perlin)
- **Procedural Generation**: GPU Gems series
- **Game Level Design**: Gamasutra articles

## 📜 License

Free to use in personal and commercial projects.

## 🤝 Support

For issues or improvements, feel free to fork and modify!

---

**Enjoy building massive open-world mountains!** 🏔️ 🎮
