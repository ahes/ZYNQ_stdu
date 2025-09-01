
// rth25_api.h
#ifndef RTH25_API_H
#define RTH25_API_H

#include <stdbool.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdint.h>
#include <errno.h>

#ifdef __cplusplus
extern "C" {
#endif


#define ALIGN64(x)   (((x) + 63) & ~63)  // 向上对齐到 64 字节


typedef enum {
    RTH25Success = 0,
    RTH25NullArgument,
    RTH25AlreadyOpen,
    RTH25InvalidDeviceIndex,
    RTH25NotOpen,
    RTH25IoctlError,
    RTH25WriteCallError,
    RTH25WriteLenError,
    RTH25ReadCallError,
    RTH25ReadLenError
} RTH25_STATUS;

typedef struct {
    int major;
    int minor;
} RTH25_VERSION, *PRTH25_VERSION;

typedef struct {
    int fd;
    bool open;
    void *map_base;
    size_t map_size;
} RTH25_DEVICE, *PRTH25_DEVICE;

static inline uint32_t htoll(uint32_t x) {
    // 如果目标是小端，这里转换为小端
    // 根据实际平台调整，示例直接返回
    return x;
}

static inline uint32_t ltohl(uint32_t x) {
    // 大小端转换示例
    return x;
}



RTH25_STATUS rth25_Version(PRTH25_VERSION version);
RTH25_STATUS rth25_OpenDeviceOnPath(const char *path, PRTH25_DEVICE device);
RTH25_STATUS rth25_CloseDevice( PRTH25_DEVICE device);
RTH25_STATUS rth25_WriteRegister(PRTH25_DEVICE device, uint32_t addr, uint32_t *data);
RTH25_STATUS rth25_ReadRegister(PRTH25_DEVICE device, uint32_t addr, uint32_t *data);
RTH25_STATUS rth25_WriteFF( PRTH25_DEVICE device, uint32_t addr,  uint32_t *data, uint32_t len);
//RTH25_STATUS rth25_ReadMemory( PRTH25_DEVICE  device, uint32_t addr,  uint32_t *data, uint32_t len);
RTH25_STATUS rth25_ReadMemory(PRTH25_DEVICE device,
                               uint32_t addr,
                               uint16_t *data1,
                               uint16_t *data2,
                               uint16_t *data3,
                               uint16_t *data4,
                               uint16_t *data5,
                               uint16_t *data6,
                               uint16_t *data7,
                               uint16_t *data8,
                               uint16_t *data9,
                               uint16_t *data10,
                               uint16_t *data11,
                               uint16_t *data12,
                               uint16_t *data13,
                               uint16_t *data14,
                               uint16_t *data15,
                               uint16_t *data16,
                               uint32_t len); // len以字节为单位



#ifdef __cplusplus
}
#endif

#endif // RTH25_API_H
