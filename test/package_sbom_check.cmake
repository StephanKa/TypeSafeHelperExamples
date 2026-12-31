foreach(
    _sbom_path
    IN
    ITEMS "${INSTALL_SBOM}"
          "${BUILD_SBOM}")
    if(NOT
       EXISTS
       "${_sbom_path}")
        message(FATAL_ERROR "SBOM file does not exist: ${_sbom_path}")
    endif()

    file(
        READ
        "${_sbom_path}"
        _sbom_json)
    string(
        JSON
        _graph_length
        ERROR_VARIABLE
        _json_error
        LENGTH "${_sbom_json}"
               "@graph")
    if(NOT
       _json_error
       STREQUAL
       "NOTFOUND")
        message(FATAL_ERROR "SBOM file is not valid SPDX JSON-LD: ${_sbom_path}: ${_json_error}")
    endif()
    if(_graph_length
       LESS
       1)
        message(FATAL_ERROR "SBOM file has an empty @graph: ${_sbom_path}")
    endif()
endforeach()
