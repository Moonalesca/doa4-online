// Command d4ro-server is the DOA4 real-online server (plan Task 7). See
// internal/app for the settings and `d4ro-server -help` for every key.
package main

import (
	"os"

	"d4ro/internal/app"
)

func main() {
	os.Exit(app.Main(os.Args[1:], os.Stdout, os.Stderr))
}
