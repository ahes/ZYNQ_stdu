// rth25_api.c
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include "RTH25_api.h"
#include "sys/ioctl.h"


// === 函数 1：返回当前 API 版本 ===
RTH25_STATUS rth25_Version(PRTH25_VERSION version)
{
    if (!version) return RTH25NullArgument;

    uint32_t addr = 0x0004;   // API版本寄存器地址
    uint32_t read_value = 0;

    RTH25_DEVICE dev = {0};
    const char *xdma0_bypass_c2h_0 = "/dev/xdma0_bypass_c2h_0";
    RTH25_STATUS status;

    // 打开设备
    status = rth25_OpenDeviceOnPath(xdma0_bypass_c2h_0, &dev);
    if (status != RTH25Success) {
        fprintf(stderr, "无法打开设备xdma0_bypass_c2h_0: %d\n", status);
        return status;
    }

    // 读取寄存器
    status = rth25_ReadRegister(&dev, addr, &read_value);
    if (status != RTH25Success) {
        fprintf(stderr, "读取寄存器失败: %d\n", status);
        rth25_CloseDevice(&dev);
        return status;
    }

    // 关闭设备
    rth25_CloseDevice(&dev);

    // 假设高16位是主版本号，低16位是次版本号
    version->major = (read_value >> 16) & 0xFFFF;
    version->minor = read_value & 0xFFFF;

    return RTH25Success;
}

// === 函数 2：打开设备路径，并设置句柄 ===
RTH25_STATUS rth25_OpenDeviceOnPath(const char *path, PRTH25_DEVICE device) {
    if (path == NULL || device == NULL)
        return RTH25NullArgument;

    if (device->open)
        return RTH25AlreadyOpen;

    // 打开设备，返回文件描述符
    int fd = open(path, O_RDWR | O_SYNC);
    if (fd < 0) {
        // 可以打印调试日志
        fprintf(stderr, "打开设备失败：%s (%s)\n", path, strerror(errno));
        return RTH25InvalidDeviceIndex;
    }

    device->fd = fd;
    device->open = true;

    return RTH25Success;
}




RTH25_STATUS rth25_CloseDevice( PRTH25_DEVICE device){
    if(device == NULL)
        return RTH25NullArgument;

    if(!(device->open))
        return RTH25NotOpen;

    if(close(device->fd)<0){
        perror("关闭设备文件描述符失败");
        // 根据设计，你可以返回错误码或继续
    }
    device->fd = -1;
    device->open = false;
    return RTH25Success;
}





RTH25_STATUS rth25_ReadRegister(PRTH25_DEVICE device, uint32_t addr, uint32_t *data) {
    if (!device || !data) return RTH25NullArgument;
    if (!device->open) return RTH25NotOpen;

    size_t page_size = sysconf(_SC_PAGE_SIZE);
    off_t page_base = addr & ~(page_size - 1);
    off_t page_offset = addr & (page_size - 1);

    // 如果没有映射，先映射
    if (device->map_base == NULL) {
        device->map_size = page_size;
        device->map_base = mmap(NULL, device->map_size, PROT_READ, MAP_SHARED, device->fd, page_base);
        if (device->map_base == MAP_FAILED) {
            perror("mmap failed");
            device->map_base = NULL;
            return RTH25IoctlError;
        }
    }

    // 注意这里假设寄存器都在同一页内
    uint32_t val = ltohl(*((volatile uint32_t *)((char *)device->map_base + page_offset)));
    *data = val;

    return RTH25Success;
}


RTH25_STATUS rth25_WriteRegister(PRTH25_DEVICE device, uint32_t addr, uint32_t *data) {
    if (!device || !data) return RTH25NullArgument;
    if (!device->open) return RTH25NotOpen;

    size_t page_size = sysconf(_SC_PAGE_SIZE);
    off_t page_base = addr & ~(page_size - 1);
    off_t page_offset = addr & (page_size - 1);

    // 如果没有映射，先映射
    if (device->map_base == NULL) {
        device->map_size = page_size;
        device->map_base = mmap(NULL, device->map_size, PROT_READ | PROT_WRITE, MAP_SHARED, device->fd, page_base);
        if (device->map_base == MAP_FAILED) {
            perror("mmap failed");
            device->map_base = NULL;
            return RTH25IoctlError;
        }
    }

    // 注意这里假设寄存器都在同一页内
    *(volatile uint32_t *)((char *)device->map_base + page_offset) = htoll(*data);
    return RTH25Success;
}


//RTH25_STATUS rth25_ReadMemory( PRTH25_DEVICE device, uint32_t addr, uint32_t *data, uint32_t len){
//    if(!device||!data){
//        return RTH25NullArgument;
//    }

//    if(device->fd < 0){
//        return RTH25NotOpen;
//    }

//    if((addr % 64 != 0)||(len % 64 != 0)){
//        return RTH25ReadLenError;
//    }

//    off_t rc = lseek(device->fd,addr,SEEK_SET);
//    if(rc != addr){
//        perror("lseek error");
//        return RTH25IoctlError;
//    }

//    ssize_t bytes_read = read(device->fd,data,len);
//    if(bytes_read < 0){
//        perror("read error");
//        return RTH25ReadCallError;
//    }

//    if((uint32_t)bytes_read != len){
//        fprintf(stderr, "Warning: bytes_read (%ld) != len (%u)\n", bytes_read, len);
//        return RTH25ReadLenError;
//    }
//    return RTH25Success;
//}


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
                               uint32_t len) // len以字节为单位
{
    if (!device || !data1 || !data2 || !data3 || !data4 || !data5 || !data6 || !data7 || !data8 ||
        !data9 || !data10 || !data11 || !data12 || !data13 || !data14 || !data15 || !data16)
    {
        return RTH25NullArgument;
    }

    if (device->fd < 0) {
        return RTH25NotOpen;
    }

    if ((addr % 64 != 0) || (len % 64 != 0)) {
        return RTH25ReadLenError;
    }

    // 临时缓冲区
    void *tmp_buf = malloc(len);

    // 读取数据
    off_t rc = lseek(device->fd, addr, SEEK_SET);
    if (rc != addr) {
        perror("lseek error");
        free(tmp_buf);
        return RTH25IoctlError;
    }

    ssize_t bytes_read = read(device->fd, tmp_buf, len);
    if (bytes_read < 0) {
        perror("read error");
        free(tmp_buf);
        return RTH25ReadCallError;
    }

    if ((uint32_t)bytes_read != len) {
        fprintf(stderr, "Warning: bytes_read (%ld) != len (%u)\n", bytes_read, len);
        free(tmp_buf);
        return RTH25ReadLenError;
    }


    const int ch_num = 32;  // 内部32通道
    const int sample_len = len / (sizeof(uint16_t) * ch_num); // 每通道样本数

    uint16_t *ch_ptrs[16] = { // 前16通道
        data1, data2, data3, data4,
        data5, data6, data7, data8,
        data9, data10, data11, data12,
        data13, data14, data15, data16
    };

    uint16_t *raw = (uint16_t *)tmp_buf;

    for (int i = 0; i < 16; ++i) { // 仅拆前16通道
        for (int j = 0; j < sample_len; ++j) {
            ch_ptrs[i][j] = raw[i * sample_len + j];
        }
    }

    free(tmp_buf);
    return RTH25Success;
}



RTH25_STATUS rth25_WriteFF(PRTH25_DEVICE device,uint32_t addr,uint32_t *data,uint32_t len) {

    if(!device||!data){
        return RTH25NullArgument;
    }

    if (device->fd < 0) {
        return RTH25NotOpen;
    }

    if ((addr % 64 != 0) || (len % 64 != 0)) {
        return RTH25WriteLenError;
    }

    // 偏移设置
    off_t rc = lseek(device->fd, addr, SEEK_SET);
    if (rc != addr) {
        perror("lseek error");
        return RTH25IoctlError;
    }

    // 写入数据
    ssize_t bytes_written = write(device->fd, data, len);
    if (bytes_written < 0) {
        perror("write error");
        return RTH25WriteCallError;
    }

    if ((uint32_t)bytes_written != len) {
        fprintf(stderr, "Warning: bytes_written (%ld) != len (%u)\n", bytes_written, len);
        return RTH25WriteLenError;
    }

    return RTH25Success;
}


RTH25_STATUS rth25_Unmap(PRTH25_DEVICE device) {
    if (!device || !device->map_base)
        return RTH25NullArgument;

    munmap(device->map_base, device->map_size);
    device->map_base = NULL;
    device->map_size = 0;

    return RTH25Success;
}


