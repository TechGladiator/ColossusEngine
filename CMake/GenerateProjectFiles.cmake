cmake_minimum_required(VERSION 3.24)

get_filename_component(REPO_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
file(MAKE_DIRECTORY "${REPO_ROOT}/ProjectFiles")

set(EDITOR_PROJECT_GUID "E14A3E85-D73F-4356-A90B-9EFC485B7C62")
set(SANDBOX_PROJECT_GUID "BFA8544A-0046-48A0-89D2-A16BDF7F6D79")
set(BUILD_PROJECT_GUID "6EBA8CA7-5B1D-4AF8-9641-0C8F5B82B772")
set(CPP_PROJECT_TYPE_GUID "8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942")

function(make_items OUT_VAR TAG)
    set(result "")
    foreach(item IN LISTS ARGN)
        string(APPEND result "    <${TAG} Include=\"${item}\" />\n")
    endforeach()
    set(${OUT_VAR} "${result}" PARENT_SCOPE)
endfunction()

function(make_project_xml OUT_VAR PROJECT_NAME PROJECT_GUID TARGET_NAME OUTPUT_NAME)
    set(source_files ${ARGN})

    set(cl_compile_files "")
    set(cl_include_files "")
    set(other_files "")

    foreach(item IN LISTS source_files)
        get_filename_component(extension "${item}" EXT)
        if(extension STREQUAL ".cpp")
            list(APPEND cl_compile_files "${item}")
        elseif(extension STREQUAL ".h" OR extension STREQUAL ".hpp")
            list(APPEND cl_include_files "${item}")
        else()
            list(APPEND other_files "${item}")
        endif()
    endforeach()

    make_items(CL_COMPILE_ITEMS "ClCompile" ${cl_compile_files})
    make_items(CL_INCLUDE_ITEMS "ClInclude" ${cl_include_files})
    make_items(NONE_ITEMS "None" ${other_files})

    set(BUILD_COMMAND "cmd /C &quot;$(SolutionDir)ProjectFiles\\InvokeTargetBuild.cmd&quot; Build ${TARGET_NAME} $(Configuration)")
    set(REBUILD_COMMAND "cmd /C &quot;$(SolutionDir)ProjectFiles\\InvokeTargetBuild.cmd&quot; Rebuild ${TARGET_NAME} $(Configuration)")
    set(CLEAN_COMMAND "cmd /C &quot;$(SolutionDir)ProjectFiles\\InvokeTargetBuild.cmd&quot; Clean ${TARGET_NAME} $(Configuration)")

    string(CONFIGURE [[<?xml version="1.0" encoding="utf-8"?>
<Project DefaultTargets="Build" ToolsVersion="Current" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup Label="ProjectConfigurations">
    <ProjectConfiguration Include="Debug|x64">
      <Configuration>Debug</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Release|x64">
      <Configuration>Release</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="RelWithDebInfo|x64">
      <Configuration>RelWithDebInfo</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="MinSizeRel|x64">
      <Configuration>MinSizeRel</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
  </ItemGroup>
  <PropertyGroup Label="Globals">
    <VCProjectVersion>17.0</VCProjectVersion>
    <ProjectGuid>{@PROJECT_GUID@}</ProjectGuid>
    <Keyword>MakeFileProj</Keyword>
    <RootNamespace>@PROJECT_NAME@</RootNamespace>
    <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" />
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration">
    <ConfigurationType>Makefile</ConfigurationType>
    <UseDebugLibraries>true</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration">
    <ConfigurationType>Makefile</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='RelWithDebInfo|x64'" Label="Configuration">
    <ConfigurationType>Makefile</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='MinSizeRel|x64'" Label="Configuration">
    <ConfigurationType>Makefile</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" />
  <ImportGroup Label="ExtensionSettings" />
  <ImportGroup Label="Shared" />
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='RelWithDebInfo|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='MinSizeRel|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <PropertyGroup Label="UserMacros" />
  <PropertyGroup>
    <NMakeBuildCommandLine>@BUILD_COMMAND@</NMakeBuildCommandLine>
    <NMakeReBuildCommandLine>@REBUILD_COMMAND@</NMakeReBuildCommandLine>
    <NMakeCleanCommandLine>@CLEAN_COMMAND@</NMakeCleanCommandLine>
    <NMakeOutput>$(SolutionDir)build\bin\$(Configuration)\@OUTPUT_NAME@.exe</NMakeOutput>
    <OutDir>$(SolutionDir)build\bin\$(Configuration)\</OutDir>
    <IntDir>$(Platform)\$(Configuration)\@PROJECT_NAME@\</IntDir>
    <LocalDebuggerCommand>$(SolutionDir)build\bin\$(Configuration)\@OUTPUT_NAME@.exe</LocalDebuggerCommand>
    <LocalDebuggerWorkingDirectory>$(SolutionDir)</LocalDebuggerWorkingDirectory>
    <LocalDebuggerDebuggerType>NativeOnly</LocalDebuggerDebuggerType>
  </PropertyGroup>
  <ItemGroup>
@CL_COMPILE_ITEMS@  </ItemGroup>
  <ItemGroup>
@CL_INCLUDE_ITEMS@  </ItemGroup>
  <ItemGroup>
@NONE_ITEMS@  </ItemGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" />
  <ImportGroup Label="ExtensionTargets" />
</Project>
]] project_xml @ONLY)

    set(${OUT_VAR} "${project_xml}" PARENT_SCOPE)
endfunction()

function(make_build_project_xml OUT_VAR PROJECT_NAME PROJECT_GUID)
    set(BUILD_COMMAND "cmd /C &quot;$(SolutionDir)ProjectFiles\\InvokeTargetBuild.cmd&quot; Build __ALL__ $(Configuration)")
    set(REBUILD_COMMAND "cmd /C &quot;$(SolutionDir)ProjectFiles\\InvokeTargetBuild.cmd&quot; Rebuild __ALL__ $(Configuration)")
    set(CLEAN_COMMAND "cmd /C &quot;$(SolutionDir)ProjectFiles\\InvokeTargetBuild.cmd&quot; Clean __ALL__ $(Configuration)")

    string(CONFIGURE [[<?xml version="1.0" encoding="utf-8"?>
<Project DefaultTargets="Build" ToolsVersion="Current" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemGroup Label="ProjectConfigurations">
    <ProjectConfiguration Include="Debug|x64">
      <Configuration>Debug</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="Release|x64">
      <Configuration>Release</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="RelWithDebInfo|x64">
      <Configuration>RelWithDebInfo</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
    <ProjectConfiguration Include="MinSizeRel|x64">
      <Configuration>MinSizeRel</Configuration>
      <Platform>x64</Platform>
    </ProjectConfiguration>
  </ItemGroup>
  <PropertyGroup Label="Globals">
    <VCProjectVersion>17.0</VCProjectVersion>
    <ProjectGuid>{@PROJECT_GUID@}</ProjectGuid>
    <Keyword>MakeFileProj</Keyword>
    <RootNamespace>@PROJECT_NAME@</RootNamespace>
    <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" />
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Debug|x64'" Label="Configuration">
    <ConfigurationType>Makefile</ConfigurationType>
    <UseDebugLibraries>true</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='Release|x64'" Label="Configuration">
    <ConfigurationType>Makefile</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='RelWithDebInfo|x64'" Label="Configuration">
    <ConfigurationType>Makefile</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
  </PropertyGroup>
  <PropertyGroup Condition="'$(Configuration)|$(Platform)'=='MinSizeRel|x64'" Label="Configuration">
    <ConfigurationType>Makefile</ConfigurationType>
    <UseDebugLibraries>false</UseDebugLibraries>
    <PlatformToolset>v143</PlatformToolset>
  </PropertyGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" />
  <ImportGroup Label="ExtensionSettings" />
  <ImportGroup Label="Shared" />
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Release|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='RelWithDebInfo|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='MinSizeRel|x64'">
    <Import Project="$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props" Condition="exists('$(UserRootDir)\Microsoft.Cpp.$(Platform).user.props')" Label="LocalAppDataPlatform" />
  </ImportGroup>
  <PropertyGroup Label="UserMacros" />
  <PropertyGroup>
    <NMakeBuildCommandLine>@BUILD_COMMAND@</NMakeBuildCommandLine>
    <NMakeReBuildCommandLine>@REBUILD_COMMAND@</NMakeReBuildCommandLine>
    <NMakeCleanCommandLine>@CLEAN_COMMAND@</NMakeCleanCommandLine>
  </PropertyGroup>
  <ItemGroup>
    <None Include="..\CMakeLists.txt" />
    <None Include="..\Engine\CMakeLists.txt" />
    <None Include="..\Editor\CMakeLists.txt" />
    <None Include="..\Sandbox\CMakeLists.txt" />
  </ItemGroup>
  <Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" />
  <ImportGroup Label="ExtensionTargets" />
</Project>
]] build_project_xml @ONLY)

    set(${OUT_VAR} "${build_project_xml}" PARENT_SCOPE)
endfunction()

make_project_xml(
    EDITOR_PROJECT_XML
    "ColossusEditor"
    "${EDITOR_PROJECT_GUID}"
    "ColossusEditor"
    "ColossusEditor"
    "..\\Editor\\EditorApp.cpp"
    "..\\Editor\\EditorLayer.cpp"
    "..\\Editor\\Panels\\ContentBrowserPanel.cpp"
    "..\\Editor\\Panels\\InspectorPanel.cpp"
    "..\\Editor\\Panels\\SceneHierarchyPanel.cpp"
    "..\\Editor\\Panels\\ViewportPanel.cpp"
    "..\\Editor\\EditorLayer.h"
    "..\\Editor\\Panels\\ContentBrowserPanel.h"
    "..\\Editor\\Panels\\InspectorPanel.h"
    "..\\Editor\\Panels\\SceneHierarchyPanel.h"
    "..\\Editor\\Panels\\ViewportPanel.h"
    "..\\CMakeLists.txt"
    "..\\Editor\\CMakeLists.txt"
)

make_project_xml(
    SANDBOX_PROJECT_XML
    "ColossusSandbox"
    "${SANDBOX_PROJECT_GUID}"
    "ColossusSandbox"
    "ColossusSandbox"
    "..\\Sandbox\\SandboxApp.cpp"
    "..\\CMakeLists.txt"
    "..\\Sandbox\\CMakeLists.txt"
)

make_build_project_xml(
    BUILD_PROJECT_XML
    "ColossusBuild"
    "${BUILD_PROJECT_GUID}"
)

file(WRITE "${REPO_ROOT}/ProjectFiles/ColossusBuild.vcxproj" "${BUILD_PROJECT_XML}")
file(WRITE "${REPO_ROOT}/ProjectFiles/ColossusEditor.vcxproj" "${EDITOR_PROJECT_XML}")
file(WRITE "${REPO_ROOT}/ProjectFiles/ColossusSandbox.vcxproj" "${SANDBOX_PROJECT_XML}")

file(WRITE "${REPO_ROOT}/ProjectFiles/InvokeTargetBuild.cmd" [=[@echo off
setlocal EnableDelayedExpansion

if "%~3"=="" (
    echo Usage: %~nx0 ^<Build^|Rebuild^|Clean^> ^<Target^> ^<Configuration^>
    exit /b 1
)

set "ACTION=%~1"
set "TARGET=%~2"
set "CONFIGURATION=%~3"
set "PROJECT_FILES_DIR=%~dp0"
for %%I in ("%PROJECT_FILES_DIR%..") do set "REPO_ROOT=%%~fI"
set "BUILD_DIR=%REPO_ROOT%\build"
set "CACHE_PATH=%BUILD_DIR%\CMakeCache.txt"
set "EXPECTED_PROJECT=%BUILD_DIR%\ALL_BUILD.vcxproj"
set "PRESET_NAME="
set "TOOLCHAIN_ARG="

if exist "%REPO_ROOT%\CMakeUserPresets.json" set "PRESET_NAME=windows-vs2022-local"
if not defined PRESET_NAME if exist "%REPO_ROOT%\CMakePresets.json" set "PRESET_NAME=windows-vs2022"
if defined COLOSSUS_CMAKE_TOOLCHAIN_FILE set "TOOLCHAIN_ARG=-DCMAKE_TOOLCHAIN_FILE=%COLOSSUS_CMAKE_TOOLCHAIN_FILE%"
if not defined TOOLCHAIN_ARG if defined CMAKE_TOOLCHAIN_FILE set "TOOLCHAIN_ARG=-DCMAKE_TOOLCHAIN_FILE=%CMAKE_TOOLCHAIN_FILE%"
if not defined TOOLCHAIN_ARG if defined VCPKG_ROOT if exist "%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake" set "TOOLCHAIN_ARG=-DCMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake"

call :Dispatch
exit /b %errorlevel%

:Configure
echo Configuring CMake build tree in "%BUILD_DIR%"
if defined PRESET_NAME (
    echo Using CMake preset "%PRESET_NAME%"
    pushd "%REPO_ROOT%"
    cmake %CMAKE_FRESH_ARG% --preset "%PRESET_NAME%"
    set "CONFIGURE_EXIT=%errorlevel%"
    popd
) else (
    cmake %CMAKE_FRESH_ARG% -S "%REPO_ROOT%" -B "%BUILD_DIR%" -G "Visual Studio 17 2022" -A x64 %TOOLCHAIN_ARG%
    set "CONFIGURE_EXIT=%errorlevel%"
)
if not "%CONFIGURE_EXIT%"=="0" exit /b %CONFIGURE_EXIT%
if exist "%EXPECTED_PROJECT%" exit /b 0

echo CMake did not generate "%EXPECTED_PROJECT%".
exit /b 1

:EnsureConfigured
set "CMAKE_FRESH_ARG="
if not exist "%CACHE_PATH%" goto Configure
if exist "%EXPECTED_PROJECT%" exit /b 0

echo Existing CMake cache found, but "%EXPECTED_PROJECT%" is missing.
echo Reconfiguring the build tree from scratch.
set "CMAKE_FRESH_ARG=--fresh"
goto Configure

:Dispatch
if /I "%ACTION%"=="Build" goto Build
if /I "%ACTION%"=="Rebuild" goto Rebuild
if /I "%ACTION%"=="Clean" goto Clean

echo Unsupported action "%ACTION%"
exit /b 1

:Build
call :EnsureConfigured
if errorlevel 1 exit /b %errorlevel%
if /I "%TARGET%"=="__ALL__" (
    cmake --build "%BUILD_DIR%" --config "%CONFIGURATION%"
) else (
    cmake --build "%BUILD_DIR%" --config "%CONFIGURATION%" --target "%TARGET%"
)
exit /b %errorlevel%

:Rebuild
call :EnsureConfigured
if errorlevel 1 exit /b %errorlevel%
cmake --build "%BUILD_DIR%" --config "%CONFIGURATION%" --target clean
if errorlevel 1 exit /b %errorlevel%
if /I "%TARGET%"=="__ALL__" (
    cmake --build "%BUILD_DIR%" --config "%CONFIGURATION%"
) else (
    cmake --build "%BUILD_DIR%" --config "%CONFIGURATION%" --target "%TARGET%"
)
exit /b %errorlevel%

:Clean
if not exist "%CACHE_PATH%" (
    echo No configured build tree found at "%BUILD_DIR%". Nothing to clean.
    exit /b 0
)

cmake --build "%BUILD_DIR%" --config "%CONFIGURATION%" --target clean
if exist "%BUILD_DIR%\bin\%CONFIGURATION%" rmdir /S /Q "%BUILD_DIR%\bin\%CONFIGURATION%"
if exist "%BUILD_DIR%\lib\%CONFIGURATION%" rmdir /S /Q "%BUILD_DIR%\lib\%CONFIGURATION%"
exit /b %errorlevel%
]=])

string(CONFIGURE [[Microsoft Visual Studio Solution File, Format Version 12.00
# Visual Studio Version 17
VisualStudioVersion = 17.0.31903.59
MinimumVisualStudioVersion = 10.0.40219.1
Project("{@CPP_PROJECT_TYPE_GUID@}") = "ColossusEditor", "ProjectFiles\ColossusEditor.vcxproj", "{@EDITOR_PROJECT_GUID@}"
EndProject
Project("{@CPP_PROJECT_TYPE_GUID@}") = "ColossusSandbox", "ProjectFiles\ColossusSandbox.vcxproj", "{@SANDBOX_PROJECT_GUID@}"
EndProject
Project("{@CPP_PROJECT_TYPE_GUID@}") = "ColossusBuild", "ProjectFiles\ColossusBuild.vcxproj", "{@BUILD_PROJECT_GUID@}"
EndProject
Global
	GlobalSection(SolutionConfigurationPlatforms) = preSolution
		Debug|x64 = Debug|x64
		Release|x64 = Release|x64
		RelWithDebInfo|x64 = RelWithDebInfo|x64
		MinSizeRel|x64 = MinSizeRel|x64
	EndGlobalSection
	GlobalSection(ProjectConfigurationPlatforms) = postSolution
		{@EDITOR_PROJECT_GUID@}.Debug|x64.ActiveCfg = Debug|x64
		{@EDITOR_PROJECT_GUID@}.Release|x64.ActiveCfg = Release|x64
		{@EDITOR_PROJECT_GUID@}.RelWithDebInfo|x64.ActiveCfg = RelWithDebInfo|x64
		{@EDITOR_PROJECT_GUID@}.MinSizeRel|x64.ActiveCfg = MinSizeRel|x64
		{@SANDBOX_PROJECT_GUID@}.Debug|x64.ActiveCfg = Debug|x64
		{@SANDBOX_PROJECT_GUID@}.Release|x64.ActiveCfg = Release|x64
		{@SANDBOX_PROJECT_GUID@}.RelWithDebInfo|x64.ActiveCfg = RelWithDebInfo|x64
		{@SANDBOX_PROJECT_GUID@}.MinSizeRel|x64.ActiveCfg = MinSizeRel|x64
		{@BUILD_PROJECT_GUID@}.Debug|x64.ActiveCfg = Debug|x64
		{@BUILD_PROJECT_GUID@}.Debug|x64.Build.0 = Debug|x64
		{@BUILD_PROJECT_GUID@}.Release|x64.ActiveCfg = Release|x64
		{@BUILD_PROJECT_GUID@}.Release|x64.Build.0 = Release|x64
		{@BUILD_PROJECT_GUID@}.RelWithDebInfo|x64.ActiveCfg = RelWithDebInfo|x64
		{@BUILD_PROJECT_GUID@}.RelWithDebInfo|x64.Build.0 = RelWithDebInfo|x64
		{@BUILD_PROJECT_GUID@}.MinSizeRel|x64.ActiveCfg = MinSizeRel|x64
		{@BUILD_PROJECT_GUID@}.MinSizeRel|x64.Build.0 = MinSizeRel|x64
	EndGlobalSection
	GlobalSection(SolutionProperties) = preSolution
		HideSolutionNode = FALSE
	EndGlobalSection
EndGlobal
]] SOLUTION_TEXT @ONLY)

file(WRITE "${REPO_ROOT}/ColossusEngine.sln" "${SOLUTION_TEXT}")

message(STATUS "Generated ${REPO_ROOT}/ColossusEngine.sln")
message(STATUS "Generated ${REPO_ROOT}/ProjectFiles/ColossusBuild.vcxproj")
message(STATUS "Generated ${REPO_ROOT}/ProjectFiles/ColossusEditor.vcxproj")
message(STATUS "Generated ${REPO_ROOT}/ProjectFiles/ColossusSandbox.vcxproj")
message(STATUS "Generated ${REPO_ROOT}/ProjectFiles/InvokeTargetBuild.cmd")
