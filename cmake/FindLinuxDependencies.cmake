# FindLinuxDependencies.cmake - Automatische Linux-GUI-Abhängigkeiten für JUCE

find_package(PkgConfig QUIET)

if(PKG_CONFIG_FOUND)
    # GTK3 für juce_gui_extra
    pkg_check_modules(GTK3 QUIET gtk+-3.0)
    if(GTK3_FOUND)
        message(STATUS "Found GTK3: ${GTK3_VERSION}")
    endif()

    # WebKit2GTK für juce_gui_extra WebBrowser
    pkg_check_modules(WEBKIT2 QUIET webkit2gtk-4.0)
    if(WEBKIT2_FOUND)
        message(STATUS "Found WebKit2GTK: ${WEBKIT2_VERSION}")
    endif()

    # CURL für juce_core HTTP
    pkg_check_modules(CURL QUIET libcurl)
    if(CURL_FOUND)
        message(STATUS "Found CURL: ${CURL_VERSION}")
    endif()

    # ALSA für juce_audio_devices
    pkg_check_modules(ALSA QUIET alsa)
    if(ALSA_FOUND)
        message(STATUS "Found ALSA: ${ALSA_VERSION}")
    endif()
endif()

# Funktion um Linux-Dependencies automatisch zu einem Target hinzuzufügen
function(target_link_linux_dependencies target_name)
    if(UNIX AND NOT APPLE)
        if(GTK3_FOUND)
            target_include_directories(${target_name} PRIVATE ${GTK3_INCLUDE_DIRS})
            target_compile_options(${target_name} PRIVATE ${GTK3_CFLAGS_OTHER})
            target_link_libraries(${target_name} PRIVATE ${GTK3_LIBRARIES})
        endif()

        if(WEBKIT2_FOUND)
            target_include_directories(${target_name} PRIVATE ${WEBKIT2_INCLUDE_DIRS})
            target_compile_options(${target_name} PRIVATE ${WEBKIT2_CFLAGS_OTHER})
            target_link_libraries(${target_name} PRIVATE ${WEBKIT2_LIBRARIES})
        endif()

        if(CURL_FOUND)
            target_include_directories(${target_name} PRIVATE ${CURL_INCLUDE_DIRS})
            target_compile_options(${target_name} PRIVATE ${CURL_CFLAGS_OTHER})
            target_link_libraries(${target_name} PRIVATE ${CURL_LIBRARIES})
        endif()
    endif()
endfunction()