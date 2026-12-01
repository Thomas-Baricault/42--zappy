#pragma once

#include <ostream>
#include <streambuf>


class NullBuffer
    : public std::streambuf
{
    private :
        static NullBuffer mBuffer;

        NullBuffer() = default;
        NullBuffer(const NullBuffer &aOther) = default;
        NullBuffer(NullBuffer &&aOther) noexcept = default;

        virtual ~NullBuffer() = default;

        NullBuffer &operator=(const NullBuffer &aOther) = default;
        NullBuffer &operator=(NullBuffer &&aOther) noexcept = default;

    protected :
        int overflow(int aC) override;

    public :
        static std::ostream mStream;
};
