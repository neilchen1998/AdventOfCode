#include "string_period.hpp"

#include <string>

size_t FindShortestPeriod(const std::string& str)
{
    size_t len = str.length();

    // Loop through different period length
    for (size_t k = 1; k <= len; ++k)
    {
        // This boolean variable helps us to jump from the most inner loop back to the most outer loop
        bool isValid = true;

        // Loop through each character in a chunk
        for (size_t j = 0; j < k; ++j)
        {
            // This denotes the first know character (other than '?') among chunks
            // If we encounter a character in a later chunk that does not match a character in the first chunk
            // then we break and jump back to the most outer loop and increase the period length by one
            char firstKnownColour = '\0';

            // Loop through each chunk
            for (size_t i = j; i < len; i += k)
            {
                char c = str[i];
                if (c != '?')
                {
                    if (firstKnownColour == '\0')
                    {
                        firstKnownColour = c;
                    }
                    else if (firstKnownColour != c)
                    {
                        isValid = false;
                        break;
                    }
                }
            }

            // Jump back to the most outer loop if we fail in the inner loop
            if (!isValid)
            {
                break;
            }
        }

        // Early return
        if (isValid)
        {
            return k;
        }
    }

    return len;
}
