#pragma once

#include "InputStream.h"

class StringInputStream : public InputStream {
    std::string data;
};