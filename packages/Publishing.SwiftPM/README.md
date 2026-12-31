# Publishing.SwiftPM

SwiftPublisher.Prepare validates a Swift system-library layout. Build stages
Package.swift at the Git root with relative source and module-map paths,
creates a local semantic version tag and resolves a fresh Swift client.
Provide Git, Swift 5.7+ and a native prefix with include and lib directories.
Clients still need the matching library at runtime. Index inclusion is a
separate human request after review of the actual distribution repository.
