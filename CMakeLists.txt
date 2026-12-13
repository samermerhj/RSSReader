cmake_minimum_required(VERSION 3.16)
project(RSSReader VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Qt 5.15 مطلوب (setTransferTimeout, SkipEmptyParts)
find_package(Qt5 5.15 REQUIRED COMPONENTS
    Widgets Network Sql Xml Svg Multimedia)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/DatabaseManager.cpp
    src/RSSFetcher.cpp
    src/NewsTicker.cpp
    src/MagazinePage.cpp
    src/SettingsDialog.cpp
    src/IconManager.cpp
    src/ImageDatabase.cpp
    src/SmartImageProvider.cpp
    src/ResourceManager.cpp
    src/SearchDialog.cpp
    src/VoiceReader.h
    src/EspeakVoiceReader.h
    src/EspeakVoiceReader.cpp
    src/PiperVoiceReader.h
    src/PiperVoiceReader.cpp
)

if (WIN32)
    list(APPEND SOURCES ${CMAKE_SOURCE_DIR}/resources/app.ico)
    add_executable(rssreader WIN32 ${SOURCES})
else()
    add_executable(rssreader ${SOURCES})
endif()

target_link_libraries(rssreader
    Qt5::Widgets
    Qt5::Network
    Qt5::Sql
    Qt5::Xml
    Qt5::Svg
    Qt5::Multimedia
)

# ---------- نسخ للتطوير ----------
foreach(sub resources translations voices)
    if (EXISTS "${CMAKE_SOURCE_DIR}/${sub}")
        add_custom_command(TARGET rssreader POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_SOURCE_DIR}/${sub}"
                "$<TARGET_FILE_DIR:rssreader>/${sub}"
            COMMENT "نسخ ${sub} إلى مجلد البناء")
    endif()
endforeach()

# ---------- التثبيت (لينكس) ----------
if (UNIX AND NOT APPLE)
    install(TARGETS rssreader RUNTIME DESTINATION bin)
    install(DIRECTORY resources/    DESTINATION share/RSSReader/resources)
    install(DIRECTORY translations/ DESTINATION share/RSSReader/translations)
    install(DIRECTORY voices/       DESTINATION share/RSSReader/voices)
    install(FILES icons/tray_icon.svg
            DESTINATION share/icons/hicolor/scalable/apps/
            RENAME rssreader.svg)
    install(FILES rssreader.desktop DESTINATION share/applications)
    install(FILES LICENSE DESTINATION share/doc/RSSReader)

    # ضبط صلاحية piper بعد التثبيت
    install(CODE "
        file(GLOB PIPER_BINS \"/usr/share/RSSReader/voices/piper/piper\")
        foreach(f \${PIPER_BINS})
            file(CHMOD \"\${f}\" PERMISSIONS
                 OWNER_READ OWNER_WRITE OWNER_EXECUTE
                 GROUP_READ GROUP_EXECUTE
                 WORLD_READ WORLD_EXECUTE)
        endforeach()
    ")
endif()

# ---------- CPack: DEB ----------
if (UNIX AND NOT APPLE)
    execute_process(
        COMMAND dpkg --print-architecture
        OUTPUT_VARIABLE DEB_ARCH
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET)
    if (NOT DEB_ARCH)
        set(DEB_ARCH "amd64")
    endif()

    set(CPACK_GENERATOR "DEB")
    set(CPACK_PACKAGE_NAME        "rssreader")
    set(CPACK_PACKAGE_VERSION     "2.0.0")
    set(CPACK_PACKAGE_CONTACT     "Samer Merhj <mjosak7@gmail.com>")
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "RSSReader - Smart News Magazine")

    set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "${DEB_ARCH}")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER   "Samer Merhj <mjosak7@gmail.com>")

    # Multimedia مطلوب (Piper يستخدم QAudioOutput)
    set(CPACK_DEBIAN_PACKAGE_DEPENDS
        "libqt5core5a, libqt5gui5, libqt5widgets5, libqt5network5, libqt5sql5, libqt5xml5, libqt5svg5, libqt5multimedia5")

    # espeak-ng موصى به (لا إلزامي لأن Piper قد يعمل مستقلاً)
    set(CPACK_DEBIAN_PACKAGE_RECOMMENDS
        "espeak-ng, fonts-noto-color-emoji, qttranslations5-l10n")

    set(CPACK_DEBIAN_PACKAGE_SECTION  "utils")
    set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
    set(CPACK_DEBIAN_PACKAGE_HOMEPAGE "https://github.com/samermerhj/RSSReader")

    set(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA
        "${CMAKE_SOURCE_DIR}/cmake/debian/postinst"
        "${CMAKE_SOURCE_DIR}/cmake/debian/postrm")

    include(CPack)
endif()
