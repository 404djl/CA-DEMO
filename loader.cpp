#include <stdio.h>
#include <QSEEComAPI.h>

int main()
{
    struct QSEECom_handle *handle = NULL;

    int ret = QSEECom_start_app(
            &handle,
            "/vendor/firmware_mnt/image",
            // "tasecacc",
            "smplap64",
            4096);

    printf("QSEECom_start_app ret=%d\n", ret);

    if (ret == 0) {
        printf("TA loaded successfully!\n");
        QSEECom_shutdown_app(&handle);
    }

    return ret;
}
