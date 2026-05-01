#include <print>
#include <arm_neon.h>

/**
 * 
 *  NEON API reference:
 *
 *  https://developer.arm.com/documentation/ihi0073/h/?lang=en 
 * 
 */

int main() {

	// Datos alineados
    float datos1[4] = {1.0, 2.0, 3.0, 4.0};
    float datos2[4] = {5.0, 6.0, 7.0, 8.0};
    float resultado[4];

    // 1. Cargar los datos en registros NEON (128 bits cada uno)
    float32x4_t v1 = vld1q_f32(datos1);
    float32x4_t v2 = vld1q_f32(datos2);

    // 2. Realizar la suma vectorial en un solo ciclo de reloj
    float32x4_t res = vmulq_f32(v1, v2);

    // 3. Almacenar de vuelta en memoria RAM
    vst1q_f32(resultado, res);

    for(int i=0; i<4; i++) std::print("{} ", resultado[i]);
    std::print("\n");
    return 0;

}
