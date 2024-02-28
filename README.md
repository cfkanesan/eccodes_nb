# eccodes-nanobind

## Installation

spack env activate -p spack-env
spack install
pip install .

## Usage

import eccodes_nb
for field in eccodes.from_file(infile):
    values = field.get_values()
