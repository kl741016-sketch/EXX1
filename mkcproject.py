#!/usr/bin/env python
import getopt, sys, os, fnmatch, re, glob, collections, argparse

"""Tool to create the eclipse .cproject file"""

__copyright__   = "Copyright 2016-2017, Marvell International Ltd. and its affiliates."

socs = { '1098R20' : 'ZaoR20',
         '1098R30' : 'ZaoR30',
       }

configuration_path = 'Build/Configuration'
main_makefile      = 'Build/Makefile.mak'
makefile_postfix   = '.mak'

default_favorites  = ['EldoraR21_Standard_E2e',
                      'ZaoR20_Standard_E2e_bics2']

def static_vars(**kwargs):
    """This decorator can be used for setting the value of 'static' variables of a function"""
    def decorate(func):
        for k in kwargs:
            setattr(func, k, kwargs[k])
        return func
    return decorate

def read_target_settings(customer, target, soc):
    """Reads the target settings"""
    target_dict = dict()

    for filename in glob.glob("Cproject_{0}_{1}_{2}_*.txt".format(customer, target, soc)):
        with open(filename) as target_settings_file:
            target_settings = target_settings_file.read()

        target_settings = target_settings.replace("\"", r"&quot;")
        lines = [line.split('=') for line in target_settings.strip().split('\n')]

        # Avoid adding things like _CLUSTER_ many times.
        # This has the drawback that only _CLUSTER_=0 will be in the .cproject file,
        # But that's currently unavoidable
        for (k,v) in lines:
            if not k in target_dict:
                target_dict[k] = v
            else:
                if (target_dict[k] != v) and (k != "_CLUSTER_"):
                    print("Warning: not adding {0} = {1}, because {0} = {2} already".format(k,v,target_dict[k]))

        os.remove(filename)

    target_settings = "\n".join('\t\t\t\t\t\t\t\t\t<listOptionValue builtIn="false" value="{0}{1}"/>'.format(k,'=' + v if v != '' else '') for (k,v) in sorted(target_dict.items(), key = lambda t: t[0]))

    return target_settings

def read_target_includes(customer, target, soc):
    """Reads the target includes"""
    target_includes = ""

    for filename in glob.glob("Cproject_Includes_{0}_{1}_{2}_*.txt".format(customer, target, soc)):
        with open(filename) as target_includes_file:
            target_includes += target_includes_file.read()

        os.remove(filename)

    target_includes = "\n".join('\t\t\t\t\t\t\t\t\t<listOptionValue builtIn="false" value="&quot;${{ProjDirPath}}/{0}&quot;"/>'.format(v) for v in sorted(set(target_includes.strip().split("\n")))) + "\n"

    return target_includes

@static_vars(counter=100)
def get_target_configuration(customer, target, soc, soc_name, target_settings, target_includes, cconfiguration, favorite = False):
    """Gets the target configuration section of the .cproject file for a target"""
    target_cconfiguration = re.sub(r"^\s*@@@TARGET_CONFIGURATION@@@", target_settings, cconfiguration, flags=re.MULTILINE)

    target_cconfiguration = target_cconfiguration.replace('@@@CUSTOMER_NAME@@@', customer.capitalize())
    target_cconfiguration = target_cconfiguration.replace('@@@SOC_NAME@@@', (" " if favorite else "") + soc_name)
    target_cconfiguration = target_cconfiguration.replace('@@@TARGET_NAME@@@', target.replace("_"," ").title())
    target_cconfiguration = target_cconfiguration.replace('@@@CUSTOMER@@@', customer)
    target_cconfiguration = target_cconfiguration.replace('@@@SOC@@@', soc_name)
    target_cconfiguration = target_cconfiguration.replace('@@@TARGET@@@', target)

    target_cconfiguration = re.sub(r"^\s*@@@TARGET_INCLUDES@@@\n", target_includes, target_cconfiguration, flags=re.MULTILINE)

    for i in range(11,-1,-1):
        target_cconfiguration = target_cconfiguration.replace('@@@RANDOM{0}@@@'.format(i), str(get_target_configuration.counter + i))

    get_target_configuration.counter += 100

    return target_cconfiguration.replace("\\", "\\\\")


def py_main(argc, argv):

    # Parse Command Line Arguments
    parser = argparse.ArgumentParser(description='Generate the Eclipse .cproject file')
    parser.add_argument('-f', '--favorites', help="File with Favorite build targets. These will end up at the top in Eclipse.")
    parser.add_argument('-x', '--exclude_favorites', action='store_true', help="Exclude favorite build targets to appear *also* in the list of normal targets.")
    parser.add_argument('-n', '--no_default_favorites', action='store_true', help="Don't include the 'default' favorites (typically the ATF targets).")
    args = parser.parse_args()

    if args.favorites is not None:
        try:
            with open (args.favorites) as f:
                favorites = f.read().splitlines()
                favorites = [x.lower() for x in favorites]
        except IOError:
            print ("Cannot open favorites file '{0}'".format(args.favorites))
            exit(1)
    else:
        favorites = []

    exclude_favorites = args.exclude_favorites

    if not args.no_default_favorites:
        global default_favorites
        default_favorites = [x.lower() for x in default_favorites]
        favorites += list(set(default_favorites) - set(favorites))

    print("Favorites: " + str(favorites))

    # Open Template files
    with open('.cproject.in', 'r') as cproject_file:
        cproject = cproject_file.read()

    with open('.cproject.cconfiguration.in', 'r') as cconfiguration_file:
        cconfiguration = cconfiguration_file.read()

    # Determine settings and includes for all targets
    target_configurations = collections.OrderedDict()
    for customer in next(os.walk(configuration_path + '/Targets'))[1]:
        print("Customer: " + customer)
        for soc in next(os.walk(configuration_path + '/Targets/{0}'.format(customer)))[1]:
            if soc in socs:
                soc_name = socs[soc]
                print("  SoC: {0} ({1})".format(soc_name,soc))
            else:
                soc_name = soc
                print("  SoC: {0}".format(soc))

            for makefile in next(os.walk(configuration_path + '/Targets/{0}/{1}'.format(customer, soc)))[2]:
                if (makefile.lower() == "common" + makefile_postfix) or (makefile == "BuildImage" + makefile_postfix):
                    continue
                target = makefile.replace(makefile_postfix,'')
                print("    " + target)

                os.system(('make cproject _OUT_BASE_=_out _CUSTOMER_={0} _TARGET_={1} SOC={2} -f ' + main_makefile).format(customer, target, soc))

                target_settings = read_target_settings(customer, target, soc)

                target_includes = read_target_includes(customer, target, soc)

                target_name = "{0}_{1}_{2}".format(soc_name, customer, target)
                target_configurations[target_name] = (customer, target, soc, soc_name, target_settings, target_includes)

    # Generate the actual 'target_configurations' text for the .cproject file
    target_configurations_text = ""

    favorite_target_configurations    = collections.OrderedDict((k,v) for (k,v) in target_configurations.items() if k.lower() in favorites)
    nonfavorite_target_configurations = collections.OrderedDict((k,v) for (k,v) in sorted(target_configurations.items(), key=lambda t: t[0]) if (not exclude_favorites) or (k.lower() not in favorites))

    # Favorites first
    for k,v in favorite_target_configurations.items():
        (customer, target, soc, soc_name, target_settings, target_includes) = v
        target_configurations_text += get_target_configuration(customer, target, soc, soc_name, target_settings, target_includes, cconfiguration, True) + "\n"

    # Non Favorites
    for k,v in nonfavorite_target_configurations.items():
        (customer, target, soc, soc_name, target_settings, target_includes) = v
        target_configurations_text += get_target_configuration(customer, target, soc, soc_name, target_settings, target_includes, cconfiguration) + "\n"

    # Generate the cproject file
    cproject = re.sub(r"^\s*@@@CCONFIGURATION@@@\n", target_configurations_text, cproject, flags=re.MULTILINE)

    with open(".cproject", "w") as cproject_file:
        cproject_file.write(cproject)

if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])

