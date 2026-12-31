# Publishing.Composer

ComposerPublisher.Prepare generates a root composer.json from a configurable
vendor/package and PSR-4 namespace. Build prepares a local Git bundle with
a stable version tag and installs from a local repository. Use PHP 8.1+
with FFI enabled, Git, Composer and a compatible native library. Verify the
installed autoloader before submitting the dedicated Git URL to Packagist.
Vendor ownership and update hooks require independent confirmation.
