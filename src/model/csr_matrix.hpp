#ifndef CSR_MATRIX_HPP_
#define CSR_MATRIX_HPP


#include <vector>


struct CsrMatrix
{
    std::vector<double> values;
    std::vector<int> row_ptr;
    std::vector<int> col_indices;
    
    int rows_count;

    void multiply(const std::vector<double>& x, std::vector<double>& res) const {
        for (int i = 0; i < rows_count; ++i) {
            double sum = 0.0;
            for (int k = row_ptr[i]; k < row_ptr[i + 1]; ++k) {
                sum += values[k] * x[col_indices[k]];
            }
            res[i] = sum;
        }
    }
};

#endif