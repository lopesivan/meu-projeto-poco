pip install conan
echo "app.name=Demo" > config.properties
make rebuild
make run ARGS=config.properties
