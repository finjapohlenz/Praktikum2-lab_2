#pragma once
#include <cstdint>
#include <vector>
#include <iostream>
#include <omp.h>


template <typename T> class Matrix {
    public:
    
        T* contents;
        const std::int32_t rows;
        const std::int32_t columns;

        Matrix(std::int32_t rows, std::int32_t columns): rows(rows), columns(columns){
            contents = new T[columns*rows];
            for(std::int32_t i = 0; i < rows; ++i){
                for(std::int32_t j = 0; j < columns; ++j){
                    contents[i*columns + j] = T(0);
                }
            }
        }

        Matrix(const Matrix<T>& other):rows(other.rows), columns(other.columns){
            contents = new T[columns*rows];
            for(std::int32_t i = 0; i < rows; ++i){
                for(std::int32_t j = 0; j < columns; ++j){
                    contents[i*columns + j] = other.get_content(i, j);
                }
            }
        }

        ~Matrix(){
            delete[] contents;
        }

        [[nodiscard]] std::int32_t get_columns() const {
            return columns;
        }
        [[nodiscard]] std::int32_t get_rows() const {
            return rows;
        }

        [[nodiscard]] std::vector<T> get_row(std::int32_t row){
            std::vector<T> ret_val;
            for(std::int32_t i = 0; i < columns; ++i){
                ret_val.push_back(get_content(row, i));
            }
            return ret_val;
        }

        [[nodiscard]] std::vector<T> get_column(std::int32_t column){
            std::vector<T> ret_val;
            for(std::int32_t i = 0; i < rows; ++i){
                ret_val.push_back(get_content(i, column));
            }
            return ret_val;
        }

        [[nodiscard]] T get_content(std::int32_t row, std::int32_t column) const {
            if((row >= rows) || (column >= columns)){
                throw std::invalid_argument("requested row or column index too large!");
            }
            return contents[row*columns + column];
        }

        void set_content(std::int32_t row, std::int32_t column, T value){
            if((row >= rows) || (column >= columns)){
                throw std::invalid_argument("requested row or column index too large!");
            }
            contents[row*columns + column] = value;
        }

        [[nodiscard]] Matrix<T> operator+(const Matrix<T>& other){
            if((columns != other.get_columns()) || (rows != other.get_rows())){
                throw std::invalid_argument("Matrix dimensions not suitable for + operator!");
            }
            Matrix<T> res(rows, columns);
            for(std::int32_t i = 0; i < rows; ++i){
                for(std::int32_t j = 0; j < columns; ++j){
                    auto cell_value = contents[i*columns + j] + other.contents[i*columns + j];
                    res.contents[i*columns + j] = cell_value;
                }
            }
            return res;
        }

        [[nodiscard]] Matrix<T> operator*(const Matrix<T>& other){
            if(columns != other.get_rows()){
                throw std::invalid_argument("Matrix dimensions not suitable for * operator!");
            }
            Matrix<T> res(rows, other.get_columns());

            for(std::int32_t i = 0; i < rows; ++i){
                for(std::int32_t j = 0; j < other.get_columns(); ++j){
                    T cell_value = 0;
                    for(std::int32_t index = 0; index < columns; ++index){
                        cell_value += contents[i*columns + index] * other.contents[index*other.columns + j];
                    }
                    res.contents[i*res.columns + j] = cell_value;
                }
            }
            return res;
        }

        Matrix<T>& operator=(const Matrix<T>& other){
            if((columns != other.get_columns()) || (rows != other.get_rows())){
                throw std::invalid_argument("Matrix dimensions not suitable for + operator!");
            }
            for(std::int32_t idx_i = 0; idx_i < other.get_rows(); ++idx_i){
                for(std::int32_t idx_j = 0; idx_j < other.get_columns(); ++idx_j){
                    contents[idx_i*columns + idx_j] = other.contents[idx_i*columns + idx_j];
                }
            }
            return *this;
        }

        [[nodiscard]] Matrix<T> openmp_add(const Matrix<T>& other){
            if((columns != other.get_columns()) || (rows != other.get_rows())){
        throw std::invalid_argument("Matrix dimensions not suitable for + operator!");
            }
            Matrix<T> res(rows, columns);
            const std::int64_t total =
            static_cast<std::int64_t>(rows) * static_cast<std::int64_t>(columns);
            #pragma omp parallel for
            for(std::int64_t idx = 0; idx < total; ++idx){
                res.contents[idx] = contents[idx] + other.contents[idx];
            }
            return res;
        }

        [[nodiscard]] Matrix<T> openmp_multiply(const Matrix<T>& other){
            if(columns != other.get_rows()){
                throw std::invalid_argument("Matrix dimensions not suitable for * operator!");
            }
            const std::int32_t out_cols = other.get_columns();
            Matrix<T> res(rows, out_cols);
            #pragma omp parallel for
            for(std::int32_t i = 0; i < rows; ++i){
                for(std::int32_t j = 0; j < out_cols; ++j){
                T cell_value = 0;
                for(std::int32_t k = 0; k < columns; ++k){
                cell_value += contents[i*columns + k] * other.contents[k*other.columns + j];
            }
            res.contents[i*res.columns + j] = cell_value;
          }
        }

         return res;
        }

        /* Do not change the code below here */
        /* These functions are used for testing purposes. */
        T* get_content_ptr(){
            return contents;
        }
};
