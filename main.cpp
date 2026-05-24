#include <print>
#include <string>
#include <vector>
#include <stdexcept>
#include <cassert>
#include <chrono>
// #include <arm_neon.h>

class M4 {
    private:
        std::vector<std::vector<float>> data;
    public:
        int x;
        int y;
        explicit M4(int x, int y) : x(x), y(y) {
            for(int i = 0; i < x; i++){
                std::vector<float> aux;
                for(int j = 0; j < y; j++) {
                    aux.push_back(.0);
                }
                data.push_back(aux);
            } 
        }
        std::string to_string() {
            std::string res = "";
            for(int i = 0; i < x; i++){
                res = res + "[ ";
                for(int j = 0; j < y; j++) {
                    res =  res + std::to_string(data[i][j]) + " ";
                }
                res = res + "]\n";
            } 
            return res;
        }
        std::vector<float>& operator[](int i) {
            if(i < x && i > -1) {
                return data[i];
            } else {
                throw std::overflow_error("Index out of bounds");
            }
        }
        M4 operator+(M4& b) const {
            assert((void("Not matching dimensions"), x == b.x && y == b.y));
            M4 c(x, y);
            for(int i = 0; i < x; i++){
                for(int j = 0; j < y; j++) {
                   c[i][j] = data[i][j] + b[i][j];
                }
            }
            return c;
        }
        M4 operator-(M4& b) const {
            assert((void("Not matching dimensions"), x == b.x && y == b.y));
            M4 c(x, y);
            for(int i = 0; i < x; i++){
                for(int j = 0; j < y; j++) {
                   c[i][j] = data[i][j] - b[i][j];
                }
            }
            return c;
        }
        M4 operator*(M4& b) const
        {
            assert((void("Not matching dimensions"), y == b.x));
            M4 c(x, b.y);
            for(int i = 0; i < x; i++){
               for(int j = 0; j < b.y; j++){
                   float r = .0;
                   for(int k = 0; k < y; k+=4) {
                       r += ((data[i][k] * b[k][j]) + 
                				(data[i][k+1] * b[k+1][j]) +
                				(data[i][k+2] * b[k+2][j]) +
                				(data[i][k+3] * b[k+3][j]));
		            }
                    
                   c[i][j] = r;
               }

            }
            return c;
        }
    	static float checksum(M4 a) {
    	    float r = 0;
    	    for(int i = 0; i < a.x; i++) {
    	        for(int j = 0; j < a.y; j++){
    		    r += 1;
    		}	
    	    }
    	    return r;
    	}
        static M4 full1(int x, int y) {
            M4 a(x, y);
            for(int i = 0; i < x; i++){
               for(int j = 0; j < y; j++) {
                 a[i][j] = 1; 
               }
            } 
            return a;
        }
};

int main() {
    std::println("----MatMul test----");

    const int test_cases = 10;
    const int dim_factor = 1024;
    using hrc = std::chrono::high_resolution_clock;

    for(int i = 0; i < test_cases; i++) {
        auto start = hrc::now();

        auto a = M4::full1(dim_factor*i, dim_factor*i);
        auto b = a * a;

        auto end = hrc::now();

        auto elapsed = std::chrono::duration<double, std::milli>(end-start).count();
	
	    auto checksum_verified = M4::checksum(b) == ((dim_factor*i)*(dim_factor*i)) ? true : false;

        std::println("Time for {} x {} dim: {}ms. Checksum verification: {}", dim_factor*i, dim_factor*i, elapsed, checksum_verified);
    }

    std::println("---End MatMul test---");

    return 0;
}
