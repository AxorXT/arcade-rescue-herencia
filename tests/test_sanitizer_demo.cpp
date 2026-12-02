#include <cstddef>
#include <vector>

#include "test_framework.hpp"

// NO INTEGRAR. Prueba que lee una posicion fuera de un vector a proposito,
// el mismo tipo de error que tenia isInside con "<=". Sin sanitizers suele
// pasar (lee memoria cercana y no comprueba nada); con AddressSanitizer el
// job "sanitizers" del CI debe fallar con heap-buffer-overflow.

TEST_CASE(sanitizer_demo_out_of_bounds) {
  std::vector<int> cells(10, 0);
  volatile std::size_t index = cells.size();  // uno de mas
  volatile int value = cells.data()[index];
  static_cast<void>(value);
}
