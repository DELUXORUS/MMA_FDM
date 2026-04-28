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
            // Используем .at() для проверки границ
            int row_start = row_ptr.at(i);
            int row_end   = row_ptr.at(i + 1); 

            for (int k = row_start; k < row_end; ++k) {
                int col_j = col_indices.at(k);
                sum += values.at(k) * x.at(col_j);
            }
            res[i] = sum;
        }
    }
};

#endif