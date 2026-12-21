QT -= gui

CONFIG += c++11 console
CONFIG -= app_bundle

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    location.cpp \
    point.cpp \
    algae.cpp \
    beautifulfish.cpp \
    fish_with_dif_tail.cpp \
    fish_with_dif_fin.cpp \
    widealgae.cpp \
    floweralgae.cpp \
    goldenfish.cpp \
    fish.cpp \
    regularalgae.cpp \
    fish_without_fins.cpp \
    bubblealgae.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    location.h \
    point.h \
    algae.h \
    beautifulfish.h \
    fish_with_dif_tail.h \
    fish_with_dif_fin.h \
    widealgae.h \
    floweralgae.h \
    goldenfish.h \
    ifish.h \
    fish.h \
    regularalgae.h \
    fish_without_fins.h \
    bubblealgae.h

LIBS += -lgdi32

