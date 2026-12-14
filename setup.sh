#!/bin/bash


if [ $HOSTNAME == "Minkowski" ]; then
    echo "Setting up environment in Minkowski"
    export G4INSTALLDIR=/home/pablo/Documentos/software/geant4-v11.1.2-install/
    export G4WORKDIR=/home/pablo/Documentos/softwareProjects/Phinder-ProtonTomography/
    export JSONCPPDIR=/home/pablo/Documentos/software/jsoncpp/
    source $G4INSTALLDIR/bin/geant4.sh
    export PYTHONPATH=$G4WORKDIR/MuonGeneration/dataAnalysis/
    source /home/pablo/Documentos/software/root_v6.28.04-install/bin/thisroot.sh
fi

if [ $HOSTNAME == "Leibniz" ]; then
    echo "Setting up environment in Leibniz"
    export G4INSTALLDIR=/home/pablo/Documentos/software/geant4-v11.3.2-install/
    export G4WORKDIR=/home/pablo/Documentos/softwareProjects/Phinder-ProtonTomography/
    export JSONCPPDIR=/home/pablo/Documentos/software/jsoncpp/
    source $G4INSTALLDIR/bin/geant4.sh
    export PYTHONPATH=$G4WORKDIR/
    export QT_QPA_PLATFORM=xcb
    source /home/pablo/Documentos/software/root-6.36.10-install/bin/thisroot.sh
fi


if [ $HOSTNAME == "gauss" ]; then
    echo "Setting up environment in Gauss"
    export G4INSTALLDIR=/home/pablo/Documentos/software/geant4-v11.3.2-install/
    export G4WORKDIR=/home/pablo/Documentos/softwareProjects/Phinder-ProtonTomography/
    export JSONCPPDIR=/home/pablo/Documentos/software/jsoncpp/
    source $G4INSTALLDIR/bin/geant4.sh
    export PYTHONPATH=$G4WORKDIR/
    export QT_QPA_PLATFORM=xcb
    source /home/pablo/Documentos/software/root-6.36.10-install/bin/thisroot.sh
fi

if [ $HOSTNAME == "Euler" ]; then
    echo "Setting up environment in Euler"
    export G4INSTALLDIR=/home/pablo/Documentos/software/geant4-v11.3.2-install/
    export G4WORKDIR=/home/pablo/Documentos/softwareProjects/Phinder-ProtonTomography/
    export JSONCPPDIR=/home/pablo/Documentos/software/jsoncpp/
    source $G4INSTALLDIR/bin/geant4.sh
    export PYTHONPATH=$G4WORKDIR/
    export QT_QPA_PLATFORM=xcb
    source /home/pablo/Documentos/software/root-6.36.10-install/bin/thisroot.sh
fi


if [ $HOSTNAME == "login2.ifca.es" ] && [ $USER == "parbol" ]; then
    echo "Setting up environment in login2"
    source /gpfs/users/parbol/virtualEnvs/python3.9/bin/activate
    export G4INSTALLDIR=/gpfs/users/parbol/geant4-v11.1.2-install
    export G4WORKDIR=/gpfs/users/parbol/Phinder-ProtonTomography/
    export JSONCPPDIR=/gpfs/users/parbol/jsoncpp/
    source $G4INSTALLDIR/bin/geant4.sh
    export PYTHONPATH=$G4WORKDIR/MuonGeneration/dataAnalysis/
    source /gpfs/users/parbol/root_v6.28.04-install/bin/thisroot.sh
fi

if [ $HOSTNAME == "login2.ifca.es" ] && [ $USER == "lopezr" ]; then
    echo "Setting up environment in login2"
    source /gpfs/users/parbol/virtualEnvs/python3.9/bin/activate
    export G4INSTALLDIR=/gpfs/users/parbol/geant4-v11.1.2-install
    export G4WORKDIR=/gpfs/users/lopezr/Phinder-ProtonTomography/
    export JSONCPPDIR=/gpfs/users/parbol/jsoncpp/
    source $G4INSTALLDIR/bin/geant4.sh
    export PYTHONPATH=$G4WORKDIR/MuonGeneration/dataAnalysis/
    source /gpfs/users/parbol/root_v6.28.04-install/bin/thisroot.sh
fi

if [ $HOSTNAME == "login2.ifca.es" ] && [ $USER == "nbabio" ]; then
    echo "Setting up environment in login2"
    source /gpfs/users/parbol/virtualEnvs/python3.9/bin/activate
    export G4INSTALLDIR=/gpfs/users/parbol/geant4-v11.1.2-install
    export G4WORKDIR=/gpfs/users/nbabio/Phinder-ProtonTomography/
    export JSONCPPDIR=/gpfs/users/parbol/jsoncpp/
    source $G4INSTALLDIR/bin/geant4.sh
    export PYTHONPATH=$G4WORKDIR/MuonGeneration/dataAnalysis/
    source /gpfs/users/parbol/root_v6.28.04-install/bin/thisroot.sh
fi

if [ $HOSTNAME == "Quesada" ]; then
    echo "Setting up environment in Quesada"
    export G4INSTALLDIR=/home/nico/Documentos/software/geant4-v11.3.2-install/
    export G4WORKDIR=/home/nico/Documentos/softwareProjects/Phinder-ProtonTomography/
    export JSONCPPDIR=/home/nico/Documentos/software/jsoncpp/
    source $G4INSTALLDIR/bin/geant4.sh
    export PYTHONPATH=$G4WORKDIR/
    export QT_QPA_PLATFORM=xcb
fi


