#pragma once


#include <string>


namespace protocol::responses
{

    class Response
    {

        public:

            virtual operator std::string() const = 0;

    };

}
