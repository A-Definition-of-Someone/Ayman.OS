FROM docker.io/ubuntu:latest

WORKDIR /edk2container

RUN ["chmod", "+x", "SetupEnvLinuxBash.sh"]
RUN ["chmod", "+x", "CreateImg.sh"]
RUN ["chmod", "+x", "EDK2ContainerImageSetup/InstallDependencies.sh"]
RUN ["chmod", "+x", "EDK2ContainerImageSetup/SetupEDK2.sh"]
RUN ["chmod", "+x", "EDK2ContainerImageSetup/BuildOvmfPkg.sh"]
RUN ["chmod", "+x", "EDK2ContainerImageSetup/BuildEFIImage.sh"]

RUN ["EDK2ContainerImageSetup/InstallDependencies.sh"]
RUN ["EDK2ContainerImageSetup/SetupEDK2.sh"]
RUN ["EDK2ContainerImageSetup/BuildOvmfPkg.sh"]

ENTRYPOINT ["EDK2ContainerImageSetup/BuildEFIImage.sh"]

VOLUME /edk2container