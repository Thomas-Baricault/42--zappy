#include "NullBuffer.hpp"


NullBuffer NullBuffer::mBuffer;

int NullBuffer::overflow(int aC)
{
    return traits_type::not_eof(aC);
}

std::ostream NullBuffer::mStream(&NullBuffer::mBuffer);
