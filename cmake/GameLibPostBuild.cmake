if(NOT DEFINED INPUT_DLL)
    message(FATAL_ERROR "INPUT_DLL is required")
endif()

if(EXISTS "${INPUT_DLL}")
    get_filename_component(_dir "${INPUT_DLL}" DIRECTORY)
    get_filename_component(_name "${INPUT_DLL}" NAME_WE)

    # Remove stale hot-reload copies from previous runs/crashes.
    file(GLOB _old_hot "${_dir}/${_name}_hot_*.dll")
    if(_old_hot)
        file(REMOVE ${_old_hot})
    endif()

    # Remove leftover timestamped copies from earlier builds.
    file(GLOB _old_timestamped "${_dir}/${_name}_????????_??????.dll")
    if(_old_timestamped)
        file(REMOVE ${_old_timestamped})
    endif()
endif()
