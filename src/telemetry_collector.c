#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define DEFAULT_INTERVAL_SECONDS 1
#define DEFAULT_SAMPLES 10
#define MAX_LINE 512

typedef struct {
    unsigned long long user;
    unsigned long long nice;
    unsigned long long system;
    unsigned long long idle;
    unsigned long long iowait;
    unsigned long long irq;
    unsigned long long softirq;
    unsigned long long steal;
} CpuStat;

static int read_cpu_stat(CpuStat *out) {
    FILE *fp = fopen("/proc/stat", "r");
    if (!fp) {
        return -1;
    }

    char line[MAX_LINE] = {0};
    if (!fgets(line, sizeof(line), fp)) {
        fclose(fp);
        return -1;
    }
    fclose(fp);

    int scanned = sscanf(
        line,
        "cpu %llu %llu %llu %llu %llu %llu %llu %llu",
        &out->user,
        &out->nice,
        &out->system,
        &out->idle,
        &out->iowait,
        &out->irq,
        &out->softirq,
        &out->steal
    );

    return scanned >= 4 ? 0 : -1;
}

static int read_mem_stat(long *mem_total_kb, long *mem_available_kb) {
    FILE *fp = fopen("/proc/meminfo", "r");
    if (!fp) {
        return -1;
    }

    char key[MAX_LINE];
    long value = 0;
    char unit[32];
    int have_total = 0;
    int have_available = 0;

    while (fscanf(fp, "%511s %ld %31s", key, &value, unit) == 3) {
        if (strcmp(key, "MemTotal:") == 0) {
            *mem_total_kb = value;
            have_total = 1;
        } else if (strcmp(key, "MemAvailable:") == 0) {
            *mem_available_kb = value;
            have_available = 1;
        }

        if (have_total && have_available) {
            break;
        }
    }

    fclose(fp);
    return (have_total && have_available) ? 0 : -1;
}

static double cpu_usage_percent(const CpuStat *prev, const CpuStat *curr) {
    unsigned long long prev_idle = prev->idle + prev->iowait;
    unsigned long long curr_idle = curr->idle + curr->iowait;

    unsigned long long prev_non_idle = prev->user + prev->nice + prev->system + prev->irq + prev->softirq + prev->steal;
    unsigned long long curr_non_idle = curr->user + curr->nice + curr->system + curr->irq + curr->softirq + curr->steal;

    unsigned long long prev_total = prev_idle + prev_non_idle;
    unsigned long long curr_total = curr_idle + curr_non_idle;

    unsigned long long totald = curr_total - prev_total;
    unsigned long long idled = curr_idle - prev_idle;

    if (totald == 0) {
        return 0.0;
    }

    return (double)(totald - idled) * 100.0 / (double)totald;
}

static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s [--interval seconds] [--samples n] [--output file]\n", prog);
}

int main(int argc, char **argv) {
    int interval = DEFAULT_INTERVAL_SECONDS;
    int samples = DEFAULT_SAMPLES;
    const char *output_path = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--interval") == 0 && i + 1 < argc) {
            interval = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--samples") == 0 && i + 1 < argc) {
            samples = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--output") == 0 && i + 1 < argc) {
            output_path = argv[++i];
        } else {
            usage(argv[0]);
            return 1;
        }
    }

    if (interval <= 0 || samples <= 0) {
        fprintf(stderr, "interval and samples must be > 0\n");
        return 1;
    }

    FILE *out = stdout;
    if (output_path) {
        out = fopen(output_path, "w");
        if (!out) {
            fprintf(stderr, "failed to open output file '%s': %s\n", output_path, strerror(errno));
            return 1;
        }
    }

    fprintf(out, "timestamp,cpu_usage_percent,mem_used_percent,mem_total_kb,mem_available_kb\n");

    CpuStat prev = {0};
    if (read_cpu_stat(&prev) != 0) {
        fprintf(stderr, "failed to read /proc/stat\n");
        if (out != stdout) fclose(out);
        return 1;
    }

    for (int i = 0; i < samples; i++) {
        sleep((unsigned int)interval);

        CpuStat curr = {0};
        if (read_cpu_stat(&curr) != 0) {
            fprintf(stderr, "failed to read /proc/stat\n");
            if (out != stdout) fclose(out);
            return 1;
        }

        long mem_total_kb = 0;
        long mem_available_kb = 0;
        if (read_mem_stat(&mem_total_kb, &mem_available_kb) != 0) {
            fprintf(stderr, "failed to read /proc/meminfo\n");
            if (out != stdout) fclose(out);
            return 1;
        }

        double cpu = cpu_usage_percent(&prev, &curr);
        double mem_used_percent = 0.0;
        if (mem_total_kb > 0) {
            mem_used_percent = ((double)(mem_total_kb - mem_available_kb) * 100.0) / (double)mem_total_kb;
        }

        time_t now = time(NULL);
        fprintf(out, "%lld,%.2f,%.2f,%ld,%ld\n",
                (long long)now,
                cpu,
                mem_used_percent,
                mem_total_kb,
                mem_available_kb);
        fflush(out);

        prev = curr;
    }

    if (out != stdout) {
        fclose(out);
    }

    return 0;
}
