workspace "SixBase"
    architecture "x64"

    configurations
    {
        "Debug",
        "Release",
        "Dist"
    }

    startproject "SixBase"

    location "."

    multiprocessorcompile "On"

OutputDir = "%{cfg.buildcfg}-%{cfg.architecture}"

CppVersion = "C++26"
MSVCToolset = "v145"

project "SixBase"
    kind "SharedLib"
    location "SixBase"
    language "C++"

    targetdir ("Bin/" .. OutputDir .. "/%{prj.name}")
    objdir ("Bin/Intermediate/" .. OutputDir .. "/%{prj.name}")

    PrecompiledHeaderInclude = "SixBasePCH.h"
    PrecompiledHeaderSource = "%{prj.name}/Source/SixBasePCH.cpp"

    files
    {
        "%{prj.name}/Source/**.h",
        "%{prj.name}/Source/**.cpp",
        "%{prj.name}/Source/**.hpp",
    }

    includedirs
    {
        "%{prj.name}/Source",
    }

    pchheader (PrecompiledHeaderInclude)
    pchsource (PrecompiledHeaderSource)

    forceincludes { PrecompiledHeaderInclude }

    links
    {
        "d3d12",
        "dxgi",
    }

    useimportlib "Off"
    mapfile "On"

    filter "system:windows"
        staticruntime "Off"
        systemversion "latest"
        toolset (MSVCToolset)
        cppdialect (CppVersion)

        defines
        {
            "NOMINMAX",
            "WIN32_LEAN_AND_MEAN"
        }

    filter "configurations:Debug"
        defines "SIXBASE_DEBUG"
        runtime "Debug"
        symbols "On"

    filter "configurations:Release"
        defines "SIXBASE_RELEASE"
        optimize "On"
        symbols "On"
        runtime "Release"

    filter "configurations:Dist"
        defines "SIXBASE_DIST"
        optimize "Full"
        symbols "Off"
        runtime "Release"
        linktimeoptimization "On"
        fatalwarnings { "All" }

    filter {}