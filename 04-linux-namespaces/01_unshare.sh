#!/bin/sh
set -eu

printf 'Before unshare: PID = %s\n' "$$"
id
for namespace in user pid net; do
    printf '%s namespace: ' "$namespace"
    readlink "/proc/$$/ns/$namespace"
done
printf '\nNetwork interfaces before unshare:\n'
cat /proc/net/dev

printf '\nCreating user, PID, and network namespaces\n'
exec unshare --user --map-root-user --pid --fork --mount-proc --net sh -eu -c '
    printf "Inside namespaces: PID = %s\n" "$$"
    id
    for namespace in user pid net; do
        printf "%s namespace: " "$namespace"
        readlink "/proc/$$/ns/$namespace"
    done

    printf "\nUser ID mapping (inside ID, outside ID, count):\n"
    cat /proc/self/uid_map
    printf "\nProcesses visible inside the PID namespace:\n"
    ps -e -o pid,ppid,comm
    printf "\nNetwork interfaces inside the network namespace:\n"
    cat /proc/net/dev
    printf "\nThe filesystem is still shared. Current directory:\n"
    pwd
'
