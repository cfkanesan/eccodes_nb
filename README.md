# eccodes-nanobind

Unofficial Python bindings for eccodes based on nanobind. This repo is not affiliated with ECMWF nor Meteoswiss. 

## Installation

    spack env activate -p spack-env
    spack install
    pip install .

## Develop

    poetry install
    poetry shell
    pip install --no-build-isolation -ve .

## Usage

    import eccodes_nb
    for field in eccodes_nb.from_file(infile):
        
        values = field.get_values()
