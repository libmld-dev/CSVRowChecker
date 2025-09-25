#include <iostream>
#include <vector>
#include "rapidcsv/src/rapidcsv.h"

int checkRow(const rapidcsv::Document &doc, const size_t ri1, const size_t ri2, const size_t ci)
{
    // max depth
    const size_t cc = doc.GetColumnCount();

    // get colum
    const std::vector<std::string> clm = doc.GetColumn<std::string>(ci);

    // compare
    const std::string s1 = clm.at(ri1);
    const std::string s2 = clm.at(ri2);
    if (s1.compare(s2) == 0)
    {
        if (ci + 1 < cc)
        {
            return checkRow(doc, ri1, ri2, ci + 1);
        }
        else
        {
            return 1;
        }
    }
    return 0;
}

int main(int argc, char const *argv[])
{
    // check args
    if (argc < 2)
    {
        std::cout << "Usage: " << argv[0] << " file" << std::endl;
        return EXIT_FAILURE;
    }

    // open document
    const rapidcsv::Document doc(argv[1]);

    // get colum
    const std::vector<std::string> clm = doc.GetColumn<std::string>(0);

    // iter rows
    const size_t size = clm.size();
    #pragma omp parallel for
    for (size_t i1 = 0; i1 < size; ++i1)
    {
        // get s1
        const std::string &s1 = clm.at(i1);

        // iter rows again
        size_t i2 = 0;
        for (const std::string &s2 : clm)
        {
            // check strings
            if (i1 != i2 && !s1.empty() && s1.compare(s2) == 0)
            {
                // check rows
                const int ret = checkRow(doc, i1, i2, 1);
                if (ret == 1)
                {
                    std::cout << "Found duplicate: (" << i1 << ", " << i2 << ")" << std::endl;
                }
            }

            ++i2;
        }
    }

    return 0;
}
