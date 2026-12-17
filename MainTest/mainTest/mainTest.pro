TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        doctest.cpp \
        email.cpp \
        letter.cpp \
        main.cpp \
        message.cpp \
        messageservice.cpp \
        user.cpp

HEADERS += \
    email.h \
    letter.h \
    message.h \
    messageservice.h \
    typemessage.h \
    user.h
