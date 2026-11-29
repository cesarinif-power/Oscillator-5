juce_add_binary_data(${RNBO_TARGET}_KnobAssets
    HEADER_NAME KnobBinaryData.h
    NAMESPACE KnobBinaryData
    SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/knob.png
        ${CMAKE_CURRENT_LIST_DIR}/volume_base.png
        ${CMAKE_CURRENT_LIST_DIR}/volume_cap.png)

target_link_libraries(${RNBO_TARGET} PRIVATE ${RNBO_TARGET}_KnobAssets)

target_sources(${RNBO_TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/CustomAudioEditor.cpp)
target_compile_definitions(${RNBO_TARGET} PRIVATE RNBO_EDITOR_NATIVE)
