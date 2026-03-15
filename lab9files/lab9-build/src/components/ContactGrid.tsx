import ContactCard from "./ContactCard";
import "../styles/ContactGrid.css";
import type {ContactObject} from '../types/Contact'



export default function ContactGrid({Contacts} : {Contacts : ContactObject[]}) {
  return (
    <>
      <section className="ContactGrid">
        {
          Contacts.map((contact)=>(
            <ContactCard key={contact.contactID} {...contact} />
          ))
        }
      </section>
    </>
  );
}
