#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void sort(int arr[], int n) {
    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
}

int abs_diff(int a, int b) {
    return abs(a - b);
}

// FCFS
void fcfs(int req[], int n, int head) {
    int seek = 0;

    printf("\nHead Movement: %d", head);

    for(int i=0;i<n;i++) {
        seek += abs_diff(head, req[i]);
        head = req[i];
        printf(" -> %d", head);
    }

    printf("\nTotal Seek Time: %d\n", seek);
}

// SSTF
void sstf(int req[], int n, int head) {
    int visited[MAX] = {0};
    int seek = 0;

    printf("\nHead Movement: %d", head);

    for(int i=0;i<n;i++) {
        int min = 1e9, idx = -1;

        for(int j=0;j<n;j++) {
            if(!visited[j] && abs_diff(head, req[j]) < min) {
                min = abs_diff(head, req[j]);
                idx = j;
            }
        }

        visited[idx] = 1;
        seek += min;
        head = req[idx];

        printf(" -> %d", head);
    }

    printf("\nTotal Seek Time: %d\n", seek);
}

// SCAN
void scan(int req[], int n, int head, int disk_size, int dir) {
    int seek = 0;
    int left[MAX], right[MAX];
    int l = 0, r = 0;

    for(int i=0;i<n;i++) {
        if(req[i] < head)
            left[l++] = req[i];
        else
            right[r++] = req[i];
    }

    sort(left, l);
    sort(right, r);

    printf("\nHead Movement: %d", head);

    if(dir == 1) { // right
        for(int i=0;i<r;i++) {
            seek += abs_diff(head, right[i]);
            head = right[i];
            printf(" -> %d", head);
        }

        // go to end
        seek += abs_diff(head, disk_size - 1);
        head = disk_size - 1;
        printf(" -> %d", head);

        for(int i=l-1;i>=0;i--) {
            seek += abs_diff(head, left[i]);
            head = left[i];
            printf(" -> %d", head);
        }
    } else { // left
        for(int i=l-1;i>=0;i--) {
            seek += abs_diff(head, left[i]);
            head = left[i];
            printf(" -> %d", head);
        }

        // go to start
        seek += abs_diff(head, 0);
        head = 0;
        printf(" -> %d", head);

        for(int i=0;i<r;i++) {
            seek += abs_diff(head, right[i]);
            head = right[i];
            printf(" -> %d", head);
        }
    }

    printf("\nTotal Seek Time: %d\n", seek);
}

// C-SCAN
void cscan(int req[], int n, int head, int disk_size) {
    int seek = 0;
    int left[MAX], right[MAX];
    int l = 0, r = 0;

    for(int i=0;i<n;i++) {
        if(req[i] < head)
            left[l++] = req[i];
        else
            right[r++] = req[i];
    }

    sort(left, l);
    sort(right, r);

    printf("\nHead Movement: %d", head);

    // move right
    for(int i=0;i<r;i++) {
        seek += abs_diff(head, right[i]);
        head = right[i];
        printf(" -> %d", head);
    }

    // go to end
    seek += abs_diff(head, disk_size - 1);
    head = disk_size - 1;
    printf(" -> %d", head);

    // jump to start
    seek += abs_diff(head, 0);
    head = 0;
    printf(" -> %d", head);

    for(int i=0;i<l;i++) {
        seek += abs_diff(head, left[i]);
        head = left[i];
        printf(" -> %d", head);
    }

    printf("\nTotal Seek Time: %d\n", seek);
}

int main() {
    int req[MAX], n, head, choice, disk_size, dir;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request sequence:\n");
    for(int i=0;i<n;i++)
        scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size: ");
    scanf("%d", &disk_size);

    while(1) {
        printf("\nDisk Scheduling Menu\n");
        printf("1. FCFS\n");
        printf("2. SSTF\n");
        printf("3. SCAN\n");
        printf("4. C-SCAN\n");
        printf("5. Exit\n");

        printf("Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                fcfs(req, n, head);
                break;

            case 2:
                sstf(req, n, head);
                break;

            case 3:
                printf("Enter direction (0 = left, 1 = right): ");
                scanf("%d", &dir);
                scan(req, n, head, disk_size, dir);
                break;

            case 4:
                cscan(req, n, head, disk_size);
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}