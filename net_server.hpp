// net_server.hpp - description of the net server module.
//
// The net server is a program entry point (main() in net_server_min.cpp),
// so it exports no functions for other modules to call. This header records
// its settings and the contract between it and the other group modules.
#ifndef NET_SERVER_HPP
#define NET_SERVER_HPP

#include <cstddef>

namespace net_server {

// Settings used by net_server_min.cpp (for reference).
constexpr int         kPort        = 8080;  // listening port
constexpr int         kBacklog     = 128;   // pending connection queue
constexpr int         kTimeoutSec  = 5;     // limit for silent clients
constexpr std::size_t kMaxLineSize = 2048;  // longest request line read
constexpr std::size_t kMaxPathSize = 512;   // longest path accepted

// What the net server does, per connection:
//   1. accept() the client and set a 5 second receive timeout.
//   2. Read the first request line, e.g. "GET /index.html?x=1 HTTP/1.1".
//   3. Only GET is accepted. Anything else gets "400 Bad Request".
//   4. Remove the query string ("?x=1"); "/" becomes "/index.html".
//   5. Call pool_submit(client_fd, path), declared in thread_pool.hpp.
//      The thread pool / http handler must send the reply and close client_fd.
//
// Command line: ./server [number_of_worker_threads]   (default 4)

}  // namespace net_server

#endif  // NET_SERVER_HPP
